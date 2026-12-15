@tool
class_name GaeaEditorCreateNodeTree
extends Tree

const NODES_FOLDER_PATH: String = "res://addons/gaea/runtime/graph_nodes/root"

@export var main_view: GaeaEditorMainView
@export var description_label: RichTextLabel
var tree_dictionary: Dictionary

var filters: Dictionary[StringName, Callable]


func _ready() -> void:
	if is_part_of_edited_scene():
		return
	populate()


func _unhandled_key_input(event: InputEvent) -> void:
	if event is InputEventKey and event.is_pressed():
		if event.is_command_or_control_pressed() and event.keycode == KEY_TAB:
			_select_next_visible(
				get_selected() if get_selected() != null else get_root(),
				1 if not event.is_shift_pressed() else -1
			)


func populate() -> void:
	clear()
	var root: TreeItem = create_item()
	hide_root = true
	tree_dictionary.clear()
	_populate_with_nodes(tree_dictionary)
	tree_dictionary["Special"] = {"Frame": &"frame"}
	#var custom_nodes_path: String = GaeaProjectSettings.get_custom_nodes_path()
	#if not custom_nodes_path.is_empty():
		#if DirAccess.dir_exists_absolute(custom_nodes_path):
			#tree_dictionary.merge(_populate_dict_with_files(
				#GaeaProjectSettings.get_custom_nodes_path(), tree_dictionary
			#))
		#else:
			#push_error("The path assigned in gaea/nodes/custom_nodes_path is not a valid path.")


	_populate_from_dictionary(tree_dictionary, root)
	root.set_collapsed_recursive(true)
	root.set_collapsed(false)


func _populate_from_dictionary(dictionary: Dictionary, parent_item: TreeItem) -> void:
	parent_item.set_selectable(0, false)
	for key: String in dictionary:
		var tree_item: TreeItem = create_item(parent_item)
		tree_item.set_text(0, key)

		if dictionary.get(key) is Dictionary:
			_populate_from_dictionary(dictionary.get(key), tree_item)
		else:
			var value: Variant = dictionary.get(key)
			tree_item.set_metadata(0, value)
			if value is GaeaNodeTreeItem:
				tree_item.set_text(0, value.get_title())
				tree_item.set_icon(0, value.get_icon())
				tree_item.set_icon_max_width(0, 16)


func _populate_with_nodes(dict: Dictionary) -> void:
	var classes: PackedStringArray
	var global_classes: Array[Dictionary] = ProjectSettings.get_global_class_list()
	for global_class in global_classes:
		var uid: String = ""
		if global_class.base == &"GaeaNodeCustom":
			uid = ResourceUID.id_to_text(ResourceLoader.get_resource_uid(global_class.path))
		else:
			var current_base: StringName = global_class.base
			var idx: int = global_classes.find_custom(
				func(value: Dictionary): return value.class == current_base
			)
			while idx != -1:
				current_base = global_classes[idx].base
				idx = global_classes.find_custom(
					func(value: Dictionary): return value.class == current_base
				)
			if current_base == &"GaeaNodeCustom":
				uid = ResourceUID.id_to_text(ResourceLoader.get_resource_uid(global_class.path))

		if GaeaNodeResource.is_valid_node_resource(uid):
			classes.append(uid)

	classes.append_array(
		Array(ClassDB.get_inheriters_from_class(&"GaeaNodeResource")).filter(GaeaNodeResource.is_valid_node_resource)
	)

	for idx in classes.size():
		var class_or_uid: String = classes[idx]
		var resource: GaeaNodeResource
		if class_or_uid.begins_with("uid://"):
			resource = load(class_or_uid).new()
		else:
			if !ClassDB.can_instantiate(class_or_uid):
				continue
			resource = ClassDB.instantiate(class_or_uid)

		if resource.is_available():
			var category_dict: Dictionary = dict
			for split in resource.get_category().split("/"):
				category_dict = category_dict.get_or_add(split, {})
			var sub_idx: int = 0
			for item in resource.get_tree_items():
				sub_idx += 1
				category_dict.get_or_add(item.get_title() + str(idx) + str(sub_idx), item)


func _on_item_activated() -> void:
	var item: TreeItem = get_selected()
	if not is_instance_valid(item):
		return
	main_view.create_node_popup.hide()
	if item.get_metadata(0) is GaeaNodeTreeItem:
		var tree_item: GaeaNodeTreeItem = item.get_metadata(0)
		var resource: GaeaNodeResource
		if tree_item.class_name.begins_with("uid://"):
			resource = load(tree_item.class_name).new()
		else:
			resource = ClassDB.instantiate(tree_item.class_name)
		if not is_instance_valid(resource):
			return

		for arg_name in tree_item.default_value_overrides:
			resource.add_default_value_override(arg_name, tree_item.default_value_overrides[arg_name])
		main_view.node_selected_for_creation.emit(resource)
	elif item.get_metadata(0) is StringName:
		main_view.special_node_selected_for_creation.emit(item.get_metadata(0))


func _on_create_button_pressed() -> void:
	_on_item_activated()


func _on_item_selected() -> void:
	var item: TreeItem = get_selected()
	if item.get_metadata(0) is GaeaNodeTreeItem:
		description_label.set_text(
			GaeaEditorUtils.get_formatted_text(item.get_metadata(0).description)
		)
	elif item.get_metadata(0) is StringName:
		match item.get_metadata(0):
			&"frame":
				description_label.set_text("A rectangular area for better organziation.")


func _on_nothing_selected() -> void:
	description_label.set_text("")


func _on_search_bar_text_changed(new_text: String) -> void:
	if new_text.is_empty():
		get_root().set_collapsed_recursive(true)
		get_root().collapsed = false
		deselect_all()
		remove_filter(&"text")
		apply_filters(false)
	else:
		get_root().set_collapsed_recursive(false)
		add_filter(
			(func(item: TreeItem, text: String) -> bool:
				return text.is_subsequence_ofn(item.get_text(0)) or text.is_empty()).bind(new_text),
				&"text"
		)


func filter_to_input_type(type: GaeaValue.ArgType) -> void:
	add_filter(
		(func(item: TreeItem, match_type: GaeaValue.ArgType) -> bool:
			if item.get_metadata(0) is not GaeaNodeTreeItem:
				return false

			for input_type in item.get_metadata(0).input_types:
				if GaeaValue.is_valid_connection(match_type, input_type):
					return true

			return false).bind(type),
			&"type"
	)


func filter_to_output_type(type: GaeaValue.ArgType) -> void:
	add_filter(
		(func(item: TreeItem, match_type: GaeaValue.ArgType) -> bool:
			if item.get_metadata(0) is not GaeaNodeTreeItem:
				return false

			for output_type in item.get_metadata(0).output_types:
				if GaeaValue.is_valid_connection(
					output_type, match_type
				):
					return true

			return false).bind(type),
			&"type"
	)


func add_filter(filter: Callable, id: StringName) -> void:
	filters[id] = filter
	apply_filters(true)


func remove_filter(id: StringName) -> void:
	filters.erase(id)


func apply_filters(scroll_to_first_found: bool) -> void:
	var item: TreeItem = get_root()
	var first_item_found: TreeItem = null

	while item.get_next_in_tree() != null:
		item = item.get_next_in_tree()
		var item_matched = filters.values().all(func(f: Callable) -> bool: return f.call(item))
		if item_matched and item.is_selectable(0):
			if first_item_found == null:
				first_item_found = item
			item.visible = true
			_show_parents_recursive(item)
		else:
			item.visible = false

	if first_item_found and scroll_to_first_found:
		scroll_to_item(first_item_found, true)
		first_item_found.select(0)
		ensure_cursor_is_visible()
	else:
		scroll_to_item(get_root(), true)
		deselect_all()


func _select_next_visible(from: TreeItem, direction: int = 1) -> void:
	if not is_instance_valid(from):
		return

	var item: TreeItem = (
		from.get_next_visible(true) if direction == 1 else from.get_prev_visible(true)
	)
	if not is_instance_valid(item):
		return

	while not item.is_selectable(0):
		item.set_collapsed_recursive(false)
		item = (item.get_next_visible(true) if direction == 1 else item.get_prev_visible(true))
	_show_parents_recursive(item)
	scroll_to_item(item)
	item.select(0)
	grab_focus()


func _show_parents_recursive(item: TreeItem) -> void:
	var parent_item: TreeItem = item.get_parent()
	while parent_item != null:
		parent_item.visible = true
		parent_item.set_collapsed_recursive(false)
		parent_item = parent_item.get_parent()


func _on_search_bar_text_submitted(_new_text: String) -> void:
	if get_selected() != null:
		_on_item_activated()
