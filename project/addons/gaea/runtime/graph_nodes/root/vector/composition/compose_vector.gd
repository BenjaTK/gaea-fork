@tool
class_name GaeaNodeComposeVector
extends GaeaNodeVectorBase
## Composes floats to vector.


func _get_title() -> String:
	return "VectorCompose"


func _get_description() -> String:
	return _get_description_for_type(_get_vector_type())


func _get_category() -> String:
	return "Vector/Composition"


func _get_description_for_type(type: VectorType) -> String:
	return (
		"Composes a [code]%s[/code] from %d numbers."
		% [
			_get_vector_type_name(type),
			2 if (type == VectorType.VECTOR2 or type == VectorType.VECTOR2I) else 3]
	)

#region Arguments
func _get_arguments_list() -> Array[StringName]:
	var array: Array[StringName] = super()
	match _get_vector_type():
		VectorType.VECTOR2, VectorType.VECTOR2I:
			array.append_array([&"x", &"y"])
		VectorType.VECTOR3, VectorType.VECTOR3I:
			array.append_array([&"x", &"y", &"z"])
	return array


func _get_argument_display_name(arg_name: StringName) -> String:
	if arg_name == &"type":
		return arg_name.capitalize()
	return arg_name


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	if arg_name == &"type":
		return super(arg_name)
	return GaeaValue.ARG_TYPE_INT if _is_integer_vector() else GaeaValue.ARG_TYPE_FLOAT
#endregion


#region Outputs
func _get_output_ports_list() -> Array[StringName]:
	return [&"vector"]


func _get_output_port_display_name(_output_name: StringName) -> String:
	return "Result"


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return _get_vector_type() as GaeaValue.ArgType


#endregion


func _get_tree_items() -> Array[GaeaNodeTreeItem]:
	var array: Array[GaeaNodeTreeItem] = []

	for i in VectorType.values():
		var item: GaeaNodeTreeItem = get_default_tree_item()
		item.add_default_value_override(&"type", i)
		item.set_icon(GaeaValue.get_display_icon(i))
		item.set_title(_get_vector_type_name(i) + "Compose")
		item.set_description(_get_description_for_type(i))
		array.append(item)

	return array


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> Variant:
	match get_arg(&"type", pouch):
		VectorType.VECTOR2:
			return Vector2(
				get_arg(&"x", pouch),
				get_arg(&"y", pouch),
			)
		VectorType.VECTOR3:
			return Vector3(
				get_arg(&"x", pouch),
				get_arg(&"y", pouch),
				get_arg(&"z", pouch),
			)
		VectorType.VECTOR2I:
			return Vector2i(
				get_arg(&"x", pouch),
				get_arg(&"y", pouch),
			)
		VectorType.VECTOR3I:
			return Vector3i(
				get_arg(&"x", pouch),
				get_arg(&"y", pouch),
				get_arg(&"z", pouch),
			)
	return null
