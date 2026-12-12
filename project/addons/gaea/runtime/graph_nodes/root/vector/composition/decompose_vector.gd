@tool
class_name GaeaNodeDecomposeVector
extends GaeaNodeVectorBase
## Decomposes vector to floats.


func _get_title() -> String:
	return "VectorDecompose"


func _get_description() -> String:
	return _get_description_for_type(_get_vector_type())


func _get_category() -> String:
	return "Vector/Composition"


func _get_description_for_type(type: VectorType) -> String:
	return (
		"Decomposes a [code]%s[/code] into %d [code]float[/code]s."
		% [
			_get_vector_type_name(type),
			2 if (type == VectorType.VECTOR2 or type == VectorType.VECTOR2I) else 3]
	)

#region Arguments
func _get_arguments_list() -> Array[StringName]:
	return [&"vector"]


func _get_argument_display_name(_arg_name: StringName) -> String:
	return ""


func _get_argument_type(_arg_name: StringName) -> GaeaValue.ArgType:
	return _get_vector_type() as GaeaValue.ArgType


#endregion


#region Outputs
func _get_output_ports_list() -> Array[StringName]:
	match _get_vector_type():
		VectorType.VECTOR2, VectorType.VECTOR2I:
			return [&"x", &"y"]
		VectorType.VECTOR3, VectorType.VECTOR3I:
			return [&"x", &"y", &"z"]
	return []


func _get_output_port_display_name(output_name: StringName) -> String:
	return output_name


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_INT if _is_integer_vector() else GaeaValue.ARG_TYPE_FLOAT


#endregion


func _get_tree_items() -> Array[GaeaNodeTreeItem]:
	var array: Array[GaeaNodeTreeItem] = []

	for i in VectorType.values():
		var item: GaeaNodeTreeItem = get_default_tree_item()
		item.add_default_value_override(&"type", i)
		item.set_icon(GaeaValue.get_display_icon(i))
		item.set_title(_get_vector_type_name(i) + "Decompose")
		item.set_description(_get_description_for_type(i))
		array.append(item)

	return array


func _get_data(output_port: StringName, pouch: GaeaGenerationPouch) -> float:
	return get_arg(&"vector", pouch)[output_port]
