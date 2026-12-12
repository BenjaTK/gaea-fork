@tool
class_name GaeaNodeVectorOp
extends GaeaNodeVectorBase
## Base class for operations between 2 vectors.

enum Operation {
	ADD,
	SUBTRACT,
	MULTIPLY,
	DIVIDE,
}


class Definition:
	var args: Array[StringName]
	var output: String
	var conversion: Callable

	func _init(_args: Array[StringName], _output: String, _conversion: Callable):
		args = _args
		output = _output
		conversion = _conversion


static var operation_definitions: Dictionary[Operation, Definition] = {
	Operation.ADD: Definition.new([&"a", &"b"], "a + b", func(a: Variant, b: Variant): return a + b),
	Operation.SUBTRACT: Definition.new([&"a", &"b"], "a - b", func(a: Variant, b: Variant): return a - b),
	Operation.MULTIPLY: Definition.new([&"a", &"b"], "a * b", func(a: Variant, b: Variant): return a * b),
	Operation.DIVIDE: Definition.new(
		[&"a", &"b"],
		"a / b",
		func(a: Variant, b: Variant): return 0 if b.is_zero_approx() else a / b
	),
}


func _init() -> void:
	argument_value_changed.connect(_on_argument_value_changed)


func _get_title() -> String:
	return "VectorOp"


func _get_category() -> String:
	return "Vector/Operations"


func _get_description() -> String:
	return _get_description_for_type_and_operation(
		_get_vector_type(), get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM)
	)


func _get_description_for_type_and_operation(type: VectorType, operation: Operation) -> String:
	var vector_name := _get_vector_type_name(type)
	match operation:
		Operation.ADD:
			return "Sums 2 [code]%s[/code]s." % vector_name
		Operation.SUBTRACT:
			return "Subtracts 2 [code]%s[/code]s." % vector_name
		Operation.MULTIPLY:
			return "Multiplies 2 [code]%s[/code]s together." % vector_name
		Operation.DIVIDE:
			return "Divides 2 [code]%s[/code]s together." % vector_name
	return ""


func _get_tree_items() -> Array[GaeaNodeTreeItem]:
	var items: Array[GaeaNodeTreeItem]
	items.append(get_default_tree_item())
	items[0].set_description("Operation between 2 [code]Vector[/code]s.")
	for vector_type in VectorType.values():
		for operation in operation_definitions.keys():
			var item: GaeaNodeTreeItem = get_default_tree_item()
			item.set_title(
				(
					"%s (%s)"
					% [
						Operation.find_key(operation).to_pascal_case(),
						operation_definitions[operation].output
					]
				)
			)
			item.set_icon(GaeaValue.get_display_icon(vector_type))
			item.set_description(_get_description_for_type_and_operation(vector_type, operation))
			item.add_default_value_override(&"type", vector_type)
			item.add_default_value_override(&"operation", operation)
			items.append(item)
	return items


func _get_arguments_list() -> Array[StringName]:
	var array: Array[StringName] = super()
	array.append(&"operation")
	array.append_array(operation_definitions.get(get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM)).args)
	return array


func _get_argument_display_name(arg_name: StringName) -> String:
	if arg_name == &"operation" or arg_name == &"type":
		return arg_name.capitalize()
	return arg_name


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	if arg_name == &"operation":
		return GaeaValue.ARG_TYPE_ENUM

	var super_value := super(arg_name)
	return super_value if super_value != GaeaValue.ARG_TYPE_NIL else get_type()


func _get_argument_hint(arg_name: StringName) -> Dictionary[String, Variant]:
	if arg_name == &"operation":
		var options: Dictionary = {}
		for operation in operation_definitions.keys():
			options.set(Operation.find_key(operation), operation)
		return {"options": options}
	return super(arg_name)


func _get_argument_default_value(arg_name: StringName) -> Variant:
	if arg_name == &"operation":
		return Operation.ADD
	return VectorType.VECTOR2 if arg_name == &"type" else super(arg_name)


func _on_argument_value_changed(arg_name: StringName, new_value: Variant) -> void:
	if arg_name == &"operation":
		notify_arguments_list_changed()
	super(arg_name, new_value)


func _get_output_ports_list() -> Array[StringName]:
	return [&"result"]


func _get_output_port_display_name(_output_name: StringName) -> String:
	return operation_definitions[get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM)].output


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return _get_vector_type() as GaeaValue.ArgType


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> Variant:
	var operation: Operation = get_arg(&"operation", pouch) as Operation
	var args: Array
	for arg_name: StringName in operation_definitions[operation].args:
		args.append(get_arg(arg_name, pouch))
	return _get_new_value(operation, args)


func _get_new_value(operation: Operation, args: Array) -> Variant:
	return operation_definitions[operation].conversion.callv(args)
