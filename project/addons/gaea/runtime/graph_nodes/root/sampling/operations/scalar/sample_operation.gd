@tool
class_name GaeaNodeSampleOp
extends GaeaNodeNumOp
## Operations between all the cells of a sample grid and a [float] number.

static var _custom_operation_definitions: Dictionary[Operation, Definition] = {}


func _get_title() -> String:
	return "SampleOp"


func _get_category() -> String:
	return "Sampling/Operations/Scalar"


func _get_description_for_operation(operation: Operation) -> String:
	match operation:
		Operation.ADD:
			return "Adds a [code]float[/code] number to all cells in [param A]."
		Operation.SUBTRACT:
			return "Adds a [code]float[/code] number from all cells in [param A]."
		Operation.MULTIPLY:
			return "Adds a [code]float[/code] number with all cells in [param A]."
		Operation.DIVIDE:
			return "Divides all cells in [param A] by a [code]float[/code] number."
		Operation.POWER:
			return (
				super(operation).replace("base", "a")
				+ "\n\nOperates over all cells of [param A], [param a] being the cells' value."
			)
		_:
			return (
				super(operation)
				+ "\n\nOperates over all cells of [param A], [param a] being the cells' value."
			)


func _get_argument_display_name(arg_name: StringName) -> String:
	if arg_name == &"a":
		return "A"
	return super(arg_name)


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	match arg_name:
		&"operation":
			return GaeaValue.ARG_TYPE_ENUM
		&"a":
			return GaeaValue.ARG_TYPE_SAMPLE
		_:
			return GaeaValue.ARG_TYPE_FLOAT


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_SAMPLE


func _get_operation_definitions() -> Dictionary[Operation, Definition]:
	if not _custom_operation_definitions.is_empty():
		return _custom_operation_definitions
	_custom_operation_definitions = super().duplicate_deep(Resource.DEEP_DUPLICATE_ALL)
	for definition: Definition in _custom_operation_definitions.values():
		# Kind of horrible code but it's fine
		definition.output = definition.output.replace("a ", "A ")
		definition.output = definition.output.replace(" a", " A")
		definition.output = definition.output.replace("a,", "A,")
		definition.output = definition.output.replace("(a)", "(A)")
		definition.output = definition.output.replace("base", "A")
	_custom_operation_definitions[Operation.POWER].args[0] = &"a"
	return _custom_operation_definitions


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> GaeaSample:
	var operation: Operation = get_arg(&"operation", pouch) as Operation
	var operation_definition: Definition = _get_operation_definitions()[operation]
	var args: Array
	var input_grid: GaeaSample = get_arg(&"a", pouch)
	for arg_name: StringName in operation_definition.args:
		if arg_name == &"a":
			continue
		args.append(get_arg(arg_name, pouch))
	var result: GaeaSample = GaeaSample.new()
	var grid_value_pos: int = _get_arguments_list().find(&"a") - 1

	for cell: Vector3i in input_grid.get_cells():
		var cell_args = args.duplicate()
		cell_args.insert(grid_value_pos, input_grid.get_cell(cell))
		result.set_cell(cell, operation_definition.conversion.callv(cell_args))
	return result
