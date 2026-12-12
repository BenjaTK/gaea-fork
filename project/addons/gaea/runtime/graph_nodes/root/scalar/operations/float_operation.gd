@tool
class_name GaeaNodeFloatOp
extends GaeaNodeNumOp
## A [float] operator.


func _get_title() -> String:
	return "FloatOp"


func _get_category() -> String:
	return "Scalar/Operations"


func _get_description_for_operation(operation: Operation) -> String:
	match operation:
		Operation.ADD:
			return "Sums 2 [code]float[/code] numbers."
		Operation.SUBTRACT:
			return "Subtracts 2 [code]float[/code] numbers."
		Operation.MULTIPLY:
			return "Multiplies 2 [code]float[/code] numbers together."
		Operation.DIVIDE:
			return "Divides 2 [code]float[/code] numbers together."
		_:
			return super(operation)


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_FLOAT
