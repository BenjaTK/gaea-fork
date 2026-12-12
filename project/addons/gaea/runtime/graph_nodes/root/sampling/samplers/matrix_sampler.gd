@tool
class_name GaeaNodeMatrixSampler
extends GaeaNodeCustom
## Sampling using 2 data grids and one matrix as reference. Mostly used to generate biome with a Whittaker Diagram.


func _get_title() -> String:
	return "MatrixSampler"


func _get_description() -> String:
	return "Sampling using 2 data grids and one matrix as reference. Mostly used to generate biome with a Whittaker Diagram."


func _get_category() -> String:
	return "Sampling/Samplers"


func _get_enums_count() -> int:
	return 0


func _get_arguments_list() -> Array[StringName]:
	return [&"x", &"y", &"matrix"]


func _get_argument_type(_arg_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_SAMPLE


func _get_output_ports_list() -> Array[StringName]:
	return [&"result"]


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_SAMPLE


func _get_data(output_port: StringName, pouch: GaeaGenerationPouch) -> Variant:
	assert(output_port == &"result", "Invalid output_port")
	var data_x: GaeaSample = get_arg(&"x", pouch)
	var data_y: GaeaSample = get_arg(&"y", pouch)
	var matrix: GaeaSample = get_arg(&"matrix", pouch)
	var result: GaeaSample = GaeaSample.new()
	for x in range(pouch.area.position.x, pouch.area.end.x):
		for y in range(pouch.area.position.y, pouch.area.end.y):
			for z in range(pouch.area.position.z, pouch.area.end.z):
				var x_position = roundi(lerpf(matrix.position.x, matrix.end.x, data_x.get_xyz(x, y, z)))
				if is_nan(x_position):
					continue
				var y_position = roundi(lerpf(matrix.position.y, matrix.end.y, data_y.get_xyz(x, y, z)))
				if is_nan(y_position):
					continue
				result.set_xyz(x, y, z, matrix.get_xyz(x_position, y_position, 0, 0.0))
	return result
