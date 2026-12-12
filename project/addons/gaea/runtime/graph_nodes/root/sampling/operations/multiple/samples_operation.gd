@tool
class_name GaeaNodeSamplesOp
extends GaeaNodeCustom
## Operation between 2 sample grids.

enum Operation { ADD, SUBTRACT, MULTIPLY, DIVIDE, LERP }


class Definition:
	var args: Array[StringName]
	var output: String
	var conversion: Callable

	func _init(_args: Array[StringName], _output: String, _conversion: Callable):
		args = _args
		output = _output
		conversion = _conversion


## All possible operations.
static var operation_definitions: Dictionary[Operation, Definition] = {
	Operation.ADD: Definition.new([&"a", &"b"], "A + B", func(a: Variant, b: Variant): return a + b),
	Operation.SUBTRACT: Definition.new([&"a", &"b"], "A - B", func(a: Variant, b: Variant): return a - b),
	Operation.MULTIPLY: Definition.new([&"a", &"b"], "A * B", func(a: Variant, b: Variant): return a * b),
	Operation.DIVIDE: Definition.new(
		[&"a", &"b"],
		"A / B",
		func(a: Variant, b: Variant): return 0 if is_zero_approx(b) else a / b
	),
	Operation.LERP: Definition.new([&"a", &"b", &"weight"], "lerp(a, b, weight)", lerpf)
}


func _init() -> void:
	argument_value_changed.connect(_on_argument_value_changed)


func _get_title() -> String:
	return "SamplesOp"


func _get_category() -> String:
	return "Sampling/Operations/Multiple"


func _get_description() -> String:
	return _get_description_for_operation(get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM))


func _get_description_for_operation(operation: Operation) -> String:
	match operation:
		Operation.ADD:
			return "Adds all cells in [param B] to all cells in [param A]."
		Operation.SUBTRACT:
			return "Adds all cells in [param B] from all cells in [param A]."
		Operation.MULTIPLY:
			return "Multiplies all cells in [param B] with all cells in [param A]."
		Operation.DIVIDE:
			return "Adds all cells in [param A] by all cells in [param B]."
		Operation.LERP:
			return "Linearly interpolates between all cells in [param A] and [param B] by [param weight]."
	return ""


func _get_tree_items() -> Array[GaeaNodeTreeItem]:
	var items: Array[GaeaNodeTreeItem]
	items.append(get_default_tree_item())
	items[0].set_description("Operation between 2 sample grids.")
	for operation in operation_definitions.keys():
		set_argument_value(&"operation", operation)
		var item: GaeaNodeTreeItem = get_default_tree_item()
		var operation_name: String = Operation.find_key(operation).to_pascal_case()
		var output_name: String = operation_definitions[operation].output
		var tree_name := "%sSamples (%s)" % [operation_name, output_name]
		item.set_title(tree_name)
		item.add_default_value_override(&"operation", operation)
		items.append(item)

	return items


func _get_arguments_list() -> Array[StringName]:
	var array: Array[StringName] = [&"operation"]
	array.append_array(operation_definitions.get(get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM)).args)
	return array


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	match arg_name:
		&"operation":
			return GaeaValue.ARG_TYPE_ENUM
		&"weight":
			return GaeaValue.ARG_TYPE_FLOAT
		_:
			return GaeaValue.ARG_TYPE_SAMPLE


func _get_argument_hint(arg_name: StringName) -> Dictionary[String, Variant]:
	if arg_name == &"operation":
		var options: Dictionary = {}
		for operation in operation_definitions.keys():
			options.set(Operation.find_key(operation), operation)
		return {"options": options}

	if arg_name == &"weight":
		return {"min": 0.0, "max": 1.0}
	return {}


func _on_argument_value_changed(arg_name: StringName, _new_value: Variant) -> void:
	if arg_name == &"operation":
		notify_arguments_list_changed()


func _get_output_ports_list() -> Array[StringName]:
	return [&"result"]


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_SAMPLE


func _get_output_port_display_name(_output_name: StringName) -> String:
	return operation_definitions[get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM)].output


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> GaeaSample:
	var operation: Operation = get_arg(&"operation", pouch) as Operation
	var a_grid: GaeaSample = get_arg(&"a", pouch)
	var b_grid: GaeaSample = get_arg(&"b", pouch)
	var result: GaeaSample = GaeaSample.new()
	var operation_definition: Definition = operation_definitions[operation]
	var static_args: Array
	for arg in operation_definition.args:
		if _get_argument_type(arg) == GaeaValue.ARG_TYPE_SAMPLE:
			continue

		static_args.append(get_arg(arg, pouch))
	for cell: Vector3i in a_grid.get_cells():
		if not b_grid.has(cell):
			continue

		result.set_cell(
			cell, operation_definition.conversion.callv(
				[a_grid.get_cell(cell), b_grid.get_cell(cell)] + static_args
			)
		)
	return result
