@tool
class_name GaeaNodeRulesPlacer
extends GaeaNodeCustom
#gdlint:disable = max-line-length
## Places [param material] on every world cell that follows [param rules] based on [param reference].
## [img]res://addons/gaea/assets/cross.svg[/img] means sample DOESN'T have a cell there,
## [img]res://addons/gaea/assets/check.svg[/img] means the opposite.
##
## For every cell in the generation area, it checks that it follows [param rules]. If it does,
## it places [param material] in that cell.[br]
## The outlined cell is the origin. Every other cell around it is in an offset from said cell.
## You can also think about it as the outlined cell having an offset of [code](0,0)[/code].[br]
## For every offset:[br]
## - If the editor has no icon, that offset has no rule. It is ignored.[br]
##     - If the offset is marked as [img]res://addons/gaea/assets/check.svg[/img],
## that offset has to have a corresponding cell in [param reference] to qualify as "following the rules".[br]
##     - If the offset is marked as [img]res://addons/gaea/assets/cross.svg[/img], it's the opposite.[br]
## If a cell doesn't follow all the rules for each offset, it won't qualify. Otherwise, the outputted [param map]
## will have [param material] there.
#gdlint:enable = max-line-length


enum CoordinateFormat {
	ALIGNED_3D = GaeaValue.COORDINATE_FORMAT_ALIGNED_3D,
	ALIGNED_2D = GaeaValue.COORDINATE_FORMAT_ALIGNED_2D,
	VERTICAL_OFFSET_2D = GaeaValue.COORDINATE_FORMAT_VERTICAL_OFFSET_2D,
	HORIZONTAL_OFFSET_2D = GaeaValue.COORDINATE_FORMAT_HORIZONTAL_OFFSET_2D
}


func _init() -> void:
	argument_value_changed.connect(_on_argument_value_changed)


func _get_title() -> String:
	return "RulesPlacer"


func _get_category() -> String:
	return "Map/Placing"


func _get_description() -> String:
	return """Places [param material] on every world cell that follows [param rules] based on [param reference].
[img]res://addons/gaea/assets/cross.svg[/img] means sample DOESN'T have a cell there,\
[img]res://addons/gaea/assets/check.svg[/img] means the opposite."""


func _get_arguments_list() -> Array[StringName]:
	return [&"format", &"radius", &"reference", &"material", &"rules"]


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	match arg_name:
		&"format": return GaeaValue.ARG_TYPE_ENUM
		&"radius": return GaeaValue.ARG_TYPE_INT
		&"reference": return GaeaValue.ARG_TYPE_SAMPLE
		&"material": return GaeaValue.ARG_TYPE_MATERIAL
		&"rules": return GaeaValue.ARG_TYPE_RULES
	return GaeaValue.ARG_TYPE_NIL


func _get_argument_hint(arg_name: StringName) -> Dictionary[String, Variant]:
	match arg_name:
		&"rules":
			return {
				&"check_mode": GaeaValue.CELL_CHECK_MODE_TRISTATE,
				&"show_origin": true,
				&"coordinate_format": get_arg_safe(&"format", GaeaValue.ARG_TYPE_ENUM),
				&"radius": get_arg_safe(&"radius", GaeaValue.ARG_TYPE_INT, 2),
			}
		&"radius":
			return {
				"min": 1,
				"max": 10,
			}
		&"format":
			return {
				"options": CoordinateFormat,
				"display_name_provider": (
					func(_id: int, key: String) -> String: return key.capitalize().trim_suffix("d") + "D"
				)
			}
	return {}


func _get_argument_default_value(arg_name: StringName) -> Variant:
	if arg_name == &"radius":
		return 2
	return GaeaValue.get_default_value(get_argument_type(arg_name))


func _has_input_slot(arg_name: StringName) -> bool:
	return arg_name != &"radius"


func _on_argument_value_changed(arg_name: StringName, _new_value: Variant) -> void:
	if arg_name == &"radius" or arg_name == &"format":
		notify_argument_hint_changed(&"rules")


func _get_output_ports_list() -> Array[StringName]:
	return [&"map"]


func _get_output_port_type(_output_name: StringName) -> GaeaValue.ArgType:
	return GaeaValue.ARG_TYPE_MAP


func _get_required_arguments() -> Array[StringName]:
	return [&"reference", &"material"]


func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> GaeaMap:
	var reference_sample: GaeaSample = get_arg(&"reference", pouch)
	var material: GaeaMaterial = get_arg(&"material", pouch)
	var result: GaeaMap = GaeaMap.new()

	var rules: Dictionary = get_arg(&"rules", pouch)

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

	for x in range(pouch.area.position.x, pouch.area.end.x):
		for y in range(pouch.area.position.y, pouch.area.end.y):
			for z in range(pouch.area.position.z, pouch.area.end.z):
				var place: bool = true
				var cell: Vector3i = Vector3i(x, y, z)
				for offset: Vector3i in rules:
					if !pouch.area.has_point(cell + offset):
						place = false
						break

					if reference_sample.has(cell + offset) != rules.get(offset):
						place = false
						break
				if place:
					result.set_cell(cell, material.execute_sample(rng, reference_sample.get_cell(cell, 0.0)))

	return result
