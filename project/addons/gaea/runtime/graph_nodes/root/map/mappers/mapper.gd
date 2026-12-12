@tool
@abstract
class_name GaeaNodeMapper
extends GaeaNodeCustom
## Abstract class for mappers.



func _get_category() -> String:
	return "Map/Mappers"


func _get_arguments_list() -> Array[StringName]:
	return [&"reference", &"material"]


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_SAMPLE if arg_name == &"reference" else GaeaValue.ARG_TYPE_MATERIAL


func _get_argument_description(arg_name: StringName) -> String:
	match arg_name:
		&"reference":
			return "A grid of type Sample, which will be used as a reference for mapping."
		&"material":
			return "The [GaeaMaterial] used for the mapping."
		_:
			return ""


func _get_output_ports_list() -> Array[StringName]:
	return [&"map"]


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_MAP


func _get_required_arguments() -> Array[StringName]:
	return [&"reference", &"material"]


func _get_output_port_description(_output_name: StringName) -> String:
	return "The final, generated map."


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> GaeaMap:
	var result: GaeaMap = GaeaMap.new()
	var reference_sample: GaeaSample = get_arg(&"reference", pouch)
	var material := get_arg(&"material", pouch) as GaeaMaterial

	if not is_instance_valid(material):
		#_log_error("Invalid material provided", graph.resources.find(self)) TODO: Implement logging.
		return result

	var rng: RandomNumberGenerator = pouch.get_rng(self)

	material = material.prepare_sample(rng)
	if not is_instance_valid(material):
		material = get_arg(&"material", pouch)
		if graph.has_node(id):
			printerr("%s:%s in node '%s' - Recursive limit reached (%d): Invalid material provided at %s" % [
				resource_path,
				graph.get_node_position(id),
				get_title(),
				GaeaMaterial.RECURSIVE_LIMIT, material.resource_path
			])
		return result

	var args: Dictionary[StringName, Variant]
	for arg in get_arguments_list():
		if arg == &"reference" or arg == &"material":
			continue
		args.set(arg, get_arg(arg, pouch))

	for cell in reference_sample.get_cells():
		if _passes_mapping(reference_sample, cell, args):
			result.set_cell(cell, material.execute_sample(rng, reference_sample.get_cell(cell)))

	return result


## Should be overriden and return [code]true[/code] if the cell at [param cell] should be mapped to [param material] in the output.
@abstract
func _passes_mapping(
	reference_sample: GaeaSample, cell: Vector3i, args: Dictionary[StringName, Variant]
) -> bool
