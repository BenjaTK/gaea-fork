@tool
@abstract
class_name GaeaNodeSetOp
extends GaeaNodeCustom

enum Operation { UNION, INTERSECTION, COMPLEMENT, DIFFERENCE }

const OPERATION_SYMBOLS := {
	Operation.UNION: "∪",
	Operation.INTERSECTION: "∩",
	Operation.COMPLEMENT: "ᶜ",
	Operation.DIFFERENCE: "-"
}


func _get_description() -> String:
	match get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM):
		Operation.UNION:
			return """Merges [param A]-[param D].
Later grids override any cells from the previous grids when valid. (B overrides A, C overrides B, etc.)"""
		Operation.INTERSECTION:
			return """Returns the intersection between [param A]-[param D].
Later grids override any cells from the previous grids when valid. (B overrides A, C overrides B, etc.)"""
		Operation.COMPLEMENT:
			return "Returns the complement of [param A]."
		Operation.DIFFERENCE:
			return "Returns all the points of [param A] without those of [param B]."
	return ""


func _init() -> void:
	argument_value_changed.connect(_on_argument_value_changed)


func _get_tree_items() -> Array[GaeaNodeTreeItem]:
	var items: Array[GaeaNodeTreeItem]
	for operation: Operation in Operation.values():
		set_argument_value(&"operation", operation)
		if get_type() == GaeaValue.ARG_TYPE_MAP and operation == Operation.COMPLEMENT:
			continue
		var item: GaeaNodeTreeItem = get_default_tree_item()
		var operation_name: String = Operation.find_key(operation).to_pascal_case()
		var symbol: String = OPERATION_SYMBOLS[operation]
		var tree_name := "%s (%s)" % [operation_name, symbol]
		item.set_title(tree_name)
		item.add_default_value_override(&"operation", operation)
		items.append(item)

	return items


func _get_arguments_list() -> Array[StringName]:
	var array: Array[StringName] = [&"operation"]
	match get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM):
		Operation.UNION, Operation.INTERSECTION:
			array.append_array([&"a", &"b", &"c", &"d"])
		Operation.COMPLEMENT:
			array.append(&"a")
		Operation.DIFFERENCE:
			array.append_array([&"a", &"b"])
	return array


func _get_argument_type(arg_name: StringName) -> GaeaValue.ArgType:
	if arg_name == &"operation": return GaeaValue.ARG_TYPE_ENUM
	return get_type()


func _get_argument_hint(arg_name: StringName) -> Dictionary[String, Variant]:
	if arg_name != &"operation":
		return {}
	var operations := Operation.duplicate()
	if get_type() == GaeaValue.ARG_TYPE_MAP:
		operations.erase(operations.find_key(Operation.COMPLEMENT))
	return { "options": operations }


func _get_output_ports_list() -> Array[StringName]:
	return [&"result"]


func _get_output_port_display_name(_output_name: StringName) -> String:
	match get_arg_safe(&"operation", GaeaValue.ARG_TYPE_ENUM):
		Operation.UNION:
			return "A ∪ B ∪ ..."
		Operation.INTERSECTION:
			return "A ∩ B ∩ ..."
		Operation.COMPLEMENT:
			return "Aᶜ"
		Operation.DIFFERENCE:
			return "A - B"
	return ""


func _on_argument_value_changed(arg_name: StringName, _new_value: Variant) -> void:
	if arg_name == &"operation":
		notify_arguments_list_changed()


# The generic Dictionary type here is expected, and the type will be updated in child classes.
func _get_data(_output_port: StringName, pouch: GaeaGenerationPouch) -> GaeaGrid:
	var grids: Array[GaeaGrid] = []
	for arg in get_arguments_list():
		if get_argument_type(arg) not in [GaeaValue.ARG_TYPE_SAMPLE, GaeaValue.ARG_TYPE_MAP]:
			continue
		var arg_grid: GaeaGrid = get_arg(arg, pouch)
		if not arg_grid.is_empty():
			grids.append(arg_grid)

	var grid: GaeaGrid = GaeaValue.get_default_value(_get_output_port_type(_output_port))

	if grids.is_empty():
		return grid

	match get_arg(&"operation", pouch):
		Operation.UNION:
			for x in range(pouch.area.position.x, pouch.area.end.x):
				for y in range(pouch.area.position.y, pouch.area.end.y):
					for z in range(pouch.area.position.z, pouch.area.end.z):
						var cell: Vector3i = Vector3i(x, y, z)
						for subgrid: GaeaGrid in grids:
							if subgrid.has(cell):
								grid.set_cell(cell, subgrid.get_cell(cell))
		Operation.INTERSECTION:
			for cell: Vector3i in grids.pop_front().get_cells():
				for subgrid: GaeaGrid in grids:
					if not subgrid.has(cell):
						grid.erase(cell)
						break
					else:
						grid.set_cell(cell, subgrid.get_cell(cell))
		Operation.COMPLEMENT:
			for x in range(pouch.area.position.x, pouch.area.end.x):
				for y in range(pouch.area.position.y, pouch.area.end.y):
					for z in range(pouch.area.position.z, pouch.area.end.z):
						var cell: Vector3i = Vector3i(x, y, z)
						if not grids.front().has(cell):
							grid.set_cell(cell, 1.0)
		Operation.DIFFERENCE:
			var grid_a: GaeaGrid = grids.pop_front()
			for cell: Vector3i in grid_a.get_cells():
				for subgrid: GaeaGrid in grids:
					if subgrid.has(cell):
						grid.erase(cell)
						break
					grid.set_cell(cell, grid_a.get_cell(cell))

	return grid
