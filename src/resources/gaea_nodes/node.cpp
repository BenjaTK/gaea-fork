#include "node.h"

#include "godot_cpp/classes/gd_script.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/project_settings.hpp"
#include "godot_cpp/classes/random_number_generator.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/resource_uid.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/error_macros.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/dictionary.hpp"
#include "godot_cpp/variant/string_name.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "resources/value.h"

using namespace godot;

// ======================== GaeaNodeTreeItem ==================================

void GaeaNodeTreeItem::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_title", "title"), &GaeaNodeTreeItem::set_title);
    ClassDB::bind_method(D_METHOD("get_title"), &GaeaNodeTreeItem::get_title);
    ClassDB::bind_method(D_METHOD("set_description", "description"), &GaeaNodeTreeItem::set_description);
    ClassDB::bind_method(D_METHOD("get_description"), &GaeaNodeTreeItem::get_description);

    ClassDB::bind_method(D_METHOD("set_class_name", "class_name"), &GaeaNodeTreeItem::set_class_name);
    ClassDB::bind_method(D_METHOD("get_class_name"), &GaeaNodeTreeItem::get_class_name);

    ClassDB::bind_method(D_METHOD("set_icon", "icon"), &GaeaNodeTreeItem::set_icon);
    ClassDB::bind_method(D_METHOD("get_icon"), &GaeaNodeTreeItem::get_icon);

    ClassDB::bind_method(D_METHOD("set_input_types", "input_types"), &GaeaNodeTreeItem::set_input_types);
    ClassDB::bind_method(D_METHOD("get_input_types"), &GaeaNodeTreeItem::get_input_types);

    ClassDB::bind_method(D_METHOD("set_output_types", "output_types"), &GaeaNodeTreeItem::set_output_types);
    ClassDB::bind_method(D_METHOD("get_output_types"), &GaeaNodeTreeItem::get_output_types);

    ClassDB::bind_method(D_METHOD("add_default_value_override", "arg_name", "value"), &GaeaNodeTreeItem::add_default_value_override);
    ClassDB::bind_method(D_METHOD("remove_default_value_override", "arg_name"), &GaeaNodeTreeItem::remove_default_value_override);
    ClassDB::bind_method(D_METHOD("get_default_value_overrides"), &GaeaNodeTreeItem::get_default_value_overrides);

    ClassDB::bind_static_method("GaeaNodeTreeItem", D_METHOD("create", "title", "class_name", "icon"), &GaeaNodeTreeItem::create);

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "title"), "set_title", "get_title");
    ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"), "set_description", "get_description");
    ADD_PROPERTY(PropertyInfo(Variant::STRING_NAME, "class_name"), "set_class_name", "get_class_name");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "icon", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"), "set_icon", "get_icon");
    ADD_PROPERTY(PropertyInfo(Variant::DICTIONARY, "default_value_overrides"), "", "get_default_value_overrides");
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "input_types", PROPERTY_HINT_ARRAY_TYPE, "GaeaValue.ArgType"), "set_input_types", "get_input_types");
    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "output_types", PROPERTY_HINT_ARRAY_TYPE, "GaeaValue.ArgType"), "set_output_types", "get_output_types");
}

Ref<GaeaNodeTreeItem> GaeaNodeTreeItem::create(const String& p_title, const StringName& p_class_name, const Ref<Texture2D>& p_icon) {
    Ref<GaeaNodeTreeItem> ref;
    ref.instantiate();
    ref->set_title(p_title);
    ref->set_class_name(p_class_name);
    ref->set_icon(p_icon);
    return ref;
}

void GaeaNodeTreeItem::set_title(const String& p_title) {
    title = p_title;
}

String GaeaNodeTreeItem::get_title() const {
    return title;
}

void GaeaNodeTreeItem::set_description(const String& p_description) {
    description = p_description;
}

String GaeaNodeTreeItem::get_description() const {
    return description;
}

void GaeaNodeTreeItem::set_class_name(const StringName& p_class_name) {
    class_name = p_class_name;
}

StringName GaeaNodeTreeItem::get_class_name() const {
    return class_name;
}

void GaeaNodeTreeItem::set_icon(const Ref<Texture2D>& p_icon) {
    icon = p_icon;
}

Ref<Texture2D> GaeaNodeTreeItem::get_icon() const {
    return icon;
}

void GaeaNodeTreeItem::set_input_types(const TypedArray<int>& p_input_types) {
    input_types = p_input_types;
}

TypedArray<int> GaeaNodeTreeItem::get_input_types() const {
    return input_types;
}

void GaeaNodeTreeItem::set_output_types(const TypedArray<int>& p_output_types) {
    output_types = p_output_types;
}

TypedArray<int> GaeaNodeTreeItem::get_output_types() const {
    return output_types;
}

void GaeaNodeTreeItem::add_default_value_override(const StringName& arg_name, const Variant& value) {
    default_value_overrides.insert(arg_name, value);
}

void GaeaNodeTreeItem::remove_default_value_override(const StringName& arg_name, const Variant& value) {
    if (default_value_overrides.has(arg_name)) { default_value_overrides.erase(arg_name); }
}

Dictionary GaeaNodeTreeItem::get_default_value_overrides() const {
    Dictionary dict;
    if (default_value_overrides.is_empty()) { return dict; }

    for (auto i = default_value_overrides.begin(); i != default_value_overrides.end(); ++i) {
        dict.set(i->key, i->value);
    }
    return dict;
}

// ======================== GaeaNodeResource ==================================

void GaeaNodeResource::_bind_methods() {
    ClassDB::bind_static_method("GaeaNodeResource", D_METHOD("is_valid_node_resource", "path"), &GaeaNodeResource::is_valid_node_resource);

    ClassDB::bind_method(D_METHOD("get_arg", "arg_name", "pouch"), &GaeaNodeResource::get_arg);
    ClassDB::bind_method(D_METHOD("get_arg_safe", "arg_name", "type", "default_value"), &GaeaNodeResource::get_arg_safe, DEFVAL(Variant()));
    ClassDB::bind_method(D_METHOD("get_data", "output_port", "pouch"), &GaeaNodeResource::get_data);
    ClassDB::bind_method(D_METHOD("traverse", "output_port", "pouch"), &GaeaNodeResource::traverse);
    ClassDB::bind_method(D_METHOD("get_seed", "pouch"), &GaeaNodeResource::get_seed);
    ClassDB::bind_method(D_METHOD("notify_added_to_graph"), &GaeaNodeResource::notify_added_to_graph);
    ClassDB::bind_method(D_METHOD("notify_removed_from_graph"), &GaeaNodeResource::notify_removed_from_graph);
    ClassDB::bind_method(D_METHOD("notify_arguments_list_changed"), &GaeaNodeResource::notify_arguments_list_changed);
    ClassDB::bind_method(D_METHOD("notify_argument_hint_changed", "arg_name"), &GaeaNodeResource::notify_argument_hint_changed);
    ClassDB::bind_method(D_METHOD("add_default_value_override", "arg_name", "default_value"), &GaeaNodeResource::add_default_value_override);
    ClassDB::bind_method(D_METHOD("remove_default_value_override", "arg_name"), &GaeaNodeResource::remove_default_value_override);
    ClassDB::bind_method(D_METHOD("get_default_value_override", "arg_name"), &GaeaNodeResource::get_default_value_override);
    ClassDB::bind_method(D_METHOD("get_tree_items"), &GaeaNodeResource::get_tree_items);
    ClassDB::bind_method(D_METHOD("get_default_tree_item"), &GaeaNodeResource::get_default_tree_item);
    ClassDB::bind_method(D_METHOD("get_title"), &GaeaNodeResource::get_title);
    ClassDB::bind_method(D_METHOD("get_description"), &GaeaNodeResource::get_description);
    ClassDB::bind_method(D_METHOD("get_category"), &GaeaNodeResource::get_category);
    ClassDB::bind_method(D_METHOD("get_extra_documentation", "section"), &GaeaNodeResource::get_extra_documentation);
    ClassDB::bind_method(D_METHOD("get_title_color"), &GaeaNodeResource::get_title_color);
    ClassDB::bind_method(D_METHOD("get_type"), &GaeaNodeResource::get_type);
    ClassDB::bind_method(D_METHOD("get_arguments_list"), &GaeaNodeResource::get_arguments_list);
    ClassDB::bind_method(D_METHOD("get_argument_type", "arg_name"), &GaeaNodeResource::get_argument_type);
    ClassDB::bind_method(D_METHOD("get_argument_default_value", "arg_name"), &GaeaNodeResource::get_argument_default_value);
    ClassDB::bind_method(D_METHOD("get_argument_display_name", "arg_name"), &GaeaNodeResource::get_argument_display_name);
    ClassDB::bind_method(D_METHOD("get_argument_description", "arg_name"), &GaeaNodeResource::get_argument_description);
    ClassDB::bind_method(D_METHOD("get_argument_hint", "arg_name"), &GaeaNodeResource::get_argument_hint);
    ClassDB::bind_method(D_METHOD("has_argument_editor", "arg_name"), &GaeaNodeResource::has_argument_editor);
    ClassDB::bind_method(D_METHOD("has_input_slot", "arg_name"), &GaeaNodeResource::has_input_slot);
    ClassDB::bind_method(D_METHOD("set_argument_value", "arg_name", "value"), &GaeaNodeResource::set_argument_value);
    ClassDB::bind_method(D_METHOD("get_required_arguments"), &GaeaNodeResource::get_required_arguments);
    ClassDB::bind_method(D_METHOD("get_output_ports_list"), &GaeaNodeResource::get_output_ports_list);
    ClassDB::bind_method(D_METHOD("get_output_port_type", "output_name"), &GaeaNodeResource::get_output_port_type);
    ClassDB::bind_method(D_METHOD("get_output_port_display_name", "output_name"), &GaeaNodeResource::get_output_port_display_name);
    ClassDB::bind_method(D_METHOD("get_output_port_description", "output_name"), &GaeaNodeResource::get_output_port_description);
    ClassDB::bind_method(D_METHOD("get_overridden_output_port_idx", "output_name"), &GaeaNodeResource::get_overridden_output_port_idx);
    ClassDB::bind_method(D_METHOD("output_name_to_connection_idx", "output_name"), &GaeaNodeResource::output_name_to_connection_idx);
    ClassDB::bind_method(D_METHOD("connection_idx_to_output_name", "idx"), &GaeaNodeResource::connection_idx_to_output_name);
    ClassDB::bind_method(D_METHOD("connection_idx_to_arg_name", "idx"), &GaeaNodeResource::connection_idx_to_arg_name);
    ClassDB::bind_method(D_METHOD("has_inputs_connected", "inputs"), &GaeaNodeResource::has_inputs_connected);
    ClassDB::bind_method(D_METHOD("register_connection", "from_node", "from_port", "to_port"), &GaeaNodeResource::register_connection);
    ClassDB::bind_method(D_METHOD("set_connections", "connections"), &GaeaNodeResource::set_connections);
    ClassDB::bind_method(D_METHOD("get_connections"), &GaeaNodeResource::get_connections);
    ClassDB::bind_method(D_METHOD("is_available"), &GaeaNodeResource::is_available);
    ClassDB::bind_method(D_METHOD("get_custom_save_data"), &GaeaNodeResource::get_custom_save_data);
    ClassDB::bind_method(D_METHOD("load_save_data", "data"), &GaeaNodeResource::load_save_data);
    ClassDB::bind_method(D_METHOD("has_documentation_button"), &GaeaNodeResource::has_documentation_button);
    ClassDB::bind_method(D_METHOD("get_scene"), &GaeaNodeResource::get_scene);
    ClassDB::bind_method(D_METHOD("get_scene_script"), &GaeaNodeResource::get_scene_script);
    ClassDB::bind_method(D_METHOD("set_graph", "graph"), &GaeaNodeResource::set_graph);
    ClassDB::bind_method(D_METHOD("get_graph"), &GaeaNodeResource::get_graph);
    ClassDB::bind_method(D_METHOD("set_salt", "salt"), &GaeaNodeResource::set_salt);
    ClassDB::bind_method(D_METHOD("get_salt"), &GaeaNodeResource::get_salt);
    ClassDB::bind_method(D_METHOD("set_id", "id"), &GaeaNodeResource::set_id);
    ClassDB::bind_method(D_METHOD("get_id"), &GaeaNodeResource::get_id);

    ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "connections", PROPERTY_HINT_ARRAY_TYPE, "Dictionary"), "set_connections", "get_connections");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "graph", PROPERTY_HINT_RESOURCE_TYPE, "GaeaGraph"), "set_graph", "get_graph");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "salt"), "set_salt", "get_salt");
    ADD_PROPERTY(PropertyInfo(Variant::INT, "id"), "set_id", "get_id");

    ADD_SIGNAL(MethodInfo(
      "traversed",
      PropertyInfo(Variant::STRING_NAME, "port"),
      PropertyInfo(Variant::NIL, "data"),
      PropertyInfo(Variant::OBJECT, "pouch", PROPERTY_HINT_RESOURCE_TYPE, "GaeaGenerationPouch")
    ));
    ADD_SIGNAL(MethodInfo("added_to_graph"));
    ADD_SIGNAL(MethodInfo("removed_from_graph"));
    ADD_SIGNAL(MethodInfo("arguments_list_changed"));
    ADD_SIGNAL(MethodInfo("argument_hint_changed", PropertyInfo(Variant::STRING_NAME, "arg_name")));
    ADD_SIGNAL(MethodInfo("argument_value_changed", PropertyInfo(Variant::STRING_NAME, "arg_name"), PropertyInfo(Variant::NIL, "new_value")));

    BIND_ENUM_CONSTANT(SECTION_TITLE)
    BIND_ENUM_CONSTANT(SECTION_DESCRIPTION)
    BIND_ENUM_CONSTANT(SECTION_ARGUMENTS)
    BIND_ENUM_CONSTANT(SECTION_OUTPUTS)
}

Variant GaeaNodeResource::get_arg(const StringName& arg_name, const Ref<GaeaGenerationPouch>& pouch) const {
    if (graph.is_valid()) { graph->call("log", 8, vformat("%s on %s", arg_name, get_title())); }// HACK

    if (!pouch.is_valid() || !GaeaValue::is_wireable(get_argument_type(arg_name))) {
        return arguments.has(arg_name) ? arguments.get(arg_name) : get_argument_default_value(arg_name);
    }

    Dictionary connection = get_argument_connection(arg_name);
    if (connection.is_empty()) {
        return arguments.has(arg_name) ? arguments.get(arg_name) : get_argument_default_value(arg_name);
    }

    int connected_id = connection.get("from_node", -1);
    Ref<GaeaNodeResource> connected_node = graph->call("get_node", connected_id);// TODO: Implement GaeaGraph.
    StringName connected_output = connected_node->connection_idx_to_output_name(connection.get("from_port", -1));
    Dictionary connected_data = connected_node->traverse(connected_output, pouch);
    if (!connected_data.has("value")) { return get_argument_default_value(arg_name); }

    Variant connected_value = connected_data.get("value", nullptr);
    int connected_type = connected_node->get_output_port_type(connected_output);
    connected_type = connected_data.get("type", connected_type);

    return GaeaValue::cast_value((GaeaValue::ArgType) connected_type, get_argument_type(arg_name), connected_value);
}

Variant GaeaNodeResource::get_arg_safe(const StringName& arg_name, GaeaValue::ArgType type, const Variant& default_value) {
    if (arguments.has(arg_name)) { return arguments.get(arg_name); }

    if (default_value_overrides.has(arg_name)) { return default_value_overrides.get(arg_name); }

    if (default_value.get_type() == Variant::NIL) { return GaeaValue::get_default_value(type); }

    return default_value;
}

bool GaeaNodeResource::use_caching(const StringName& output_port) const {
    return true;
}

Ref<GaeaNodeResource> GaeaNodeResource::get_connected_resource(const StringName& arg_name) const {
    Dictionary connection = get_argument_connection(arg_name);
    if (connection.is_empty()) { return nullptr; }

    Ref<GaeaNodeResource> resource = graph->call("get_node", connection.get("from_node", -1));// TODO: Implement GaeaGraph
    return resource;
}

Dictionary GaeaNodeResource::get_argument_connection(const StringName& arg_name) const {
    if (!GaeaValue::is_wireable(get_argument_type(arg_name))) { return {}; }

    TypedArray<StringName> arguments_list = get_arguments_list();
    TypedArray<StringName> arguments_with_inputs;
    for (uint i = 0; i < arguments_list.size(); i++) {
        if (has_input_slot(arguments_list[i])) { arguments_with_inputs.append(arguments_list[i]); }
    }
    int idx = arguments_with_inputs.find(arg_name);
    if (idx == -1) { return {}; }

    for (int i = 0; i < connections.size(); i++) {
        Dictionary curr_connection = connections[i];
        int to_port = curr_connection.get("to_port", -1);
        if (to_port == idx) { return curr_connection; }
    }

    return Dictionary();
}

int GaeaNodeResource::get_seed(const Ref<GaeaGenerationPouch> pouch) const {
    return pouch->get_settings()->get_seed() + salt;
}

void GaeaNodeResource::define_rng(const Ref<GaeaGenerationPouch>& pouch) const {
    Ref<RandomNumberGenerator> rng;
    rng.instantiate();
    rng->set_seed(get_seed(pouch));
    pouch->set_rng(Ref<GaeaNodeResource>(this), rng);
}

Dictionary GaeaNodeResource::traverse(const StringName& output_port, const Ref<GaeaGenerationPouch>& pouch) {
    graph->call("log", 2, get_title());// HACK

    if (pouch->is_cancelled()) { return Dictionary(); }

    if (!has_inputs_connected(get_required_arguments())) { return Dictionary(); }

    Variant data;
    bool do_cache = use_caching(output_port);
    if (do_cache && pouch->has_cache(Ref<GaeaNodeResource>(this), output_port)) {
        data = pouch->get_cache(Ref<GaeaNodeResource>(this), output_port);
    } else {
        define_rng(pouch);
        graph->call("log", 4, vformat("%s from port %s", get_title(), output_port));// HACK
        data = get_data(output_port, pouch);

        if (do_cache) { pouch->set_cache(Ref<GaeaNodeResource>(this), output_port, data); }
    }
    emit_signal("traversed", output_port, data, pouch);

    Dictionary dict;
    dict.set(StringName("value"), data);
    dict.set(StringName("type"), get_output_port_type(output_port));
    return dict;
}

void GaeaNodeResource::notify_added_to_graph() {
    emit_signal("added_to_graph");
}

void GaeaNodeResource::notify_removed_from_graph() {
    emit_signal("removed_from_graph");
}

void GaeaNodeResource::notify_arguments_list_changed() {
    emit_signal("arguments_list_changed");
}

void GaeaNodeResource::notify_argument_hint_changed(const StringName& arg_name) {
    emit_signal("argument_hint_changed", arg_name);
}

void GaeaNodeResource::add_default_value_override(const StringName& arg_name, const Variant& value) {
    default_value_overrides.insert(arg_name, value);
}

void GaeaNodeResource::remove_default_value_override(const StringName& arg_name) {
    default_value_overrides.erase(arg_name);
}

Variant GaeaNodeResource::get_default_value_override(const StringName& arg_name) const {
    return default_value_overrides.get(arg_name);
}

TypedArray<Ref<GaeaNodeTreeItem>> GaeaNodeResource::get_tree_items() const {
    TypedArray<Ref<GaeaNodeTreeItem>> arr;
    arr.append(get_default_tree_item());
    return arr;
}

Ref<GaeaNodeTreeItem> GaeaNodeResource::get_default_tree_item() const {
    Ref<GaeaNodeTreeItem> item = GaeaNodeTreeItem::create(get_title(), get_class(), GaeaValue::get_display_icon(get_type()));
    item->set_description(get_description());
    TypedArray<StringName> arguments_list = get_arguments_list();
    TypedArray<int> input_types;
    for (uint i = 0; i < arguments_list.size(); i++) {
        if (has_input_slot(arguments_list[i])) { input_types.append(get_argument_type(arguments_list[i])); }
    }
    item->set_input_types(input_types);

    TypedArray<StringName> output_ports_list = get_output_ports_list();
    TypedArray<int> output_types;
    for (uint i = 0; i < output_ports_list.size(); i++) {
        output_types.append(get_output_port_type(output_ports_list[i]));
    }
    item->set_output_types(output_types);
    return item;
}

String GaeaNodeResource::get_description() const {
    return "There is currently no description for this node.";
}

String GaeaNodeResource::get_extra_documentation(const DocumentationSection section) const {
    return "";
}

Color GaeaNodeResource::get_title_color() const {
    return GaeaValue::get_color(get_type());
}

GaeaValue::ArgType GaeaNodeResource::get_type() const {
    TypedArray<StringName> output_ports_list = get_output_ports_list();
    if (!output_ports_list.is_empty()) { return get_output_port_type(output_ports_list.back()); }
    return GaeaValue::ARG_TYPE_NIL;
}

Variant GaeaNodeResource::get_argument_default_value(const StringName& arg_name) const {
    return GaeaValue::get_default_value(get_argument_type(arg_name));
}

String GaeaNodeResource::get_argument_display_name(const StringName& arg_name) const {
    return arg_name.trim_prefix("CATEGORY_").capitalize();
}

String GaeaNodeResource::get_argument_description(const StringName& arg_name) const {
    return vformat("There is currently no description for the argument [code]%s[/code]", arg_name);
}

Dictionary GaeaNodeResource::get_argument_hint(const StringName& arg_name) const {
    return Dictionary();
}

bool GaeaNodeResource::has_argument_editor(const StringName& arg_name) const {
    return true;
}

bool GaeaNodeResource::has_input_slot(const StringName& arg_name) const {
    return GaeaValue::is_wireable(get_argument_type(arg_name));
}

void GaeaNodeResource::set_argument_value(const StringName& arg_name, const Variant& value) {
    arguments.insert(arg_name, value);
    emit_signal("argument_value_changed", arg_name, value);
}

TypedArray<StringName> GaeaNodeResource::get_required_arguments() const {
    return TypedArray<StringName>();
}

String GaeaNodeResource::get_output_port_display_name(const StringName& output_name) const {
    return output_name.capitalize();
}

String GaeaNodeResource::get_output_port_description(const StringName& output_name) const {
    return vformat("There is currently no description for the output [code]%s[/code]", output_name);
}

int GaeaNodeResource::get_overridden_output_port_idx(const StringName& output_name) const {
    return -1;
}

int GaeaNodeResource::output_name_to_connection_idx(const StringName& output_name) const {
    return get_output_ports_list().find(output_name);
}

StringName GaeaNodeResource::connection_idx_to_output_name(const int idx) const {
    if (get_output_ports_list().size() <= idx || idx < 0) { return ""; }

    return get_output_ports_list().get(idx);
}

bool GaeaNodeResource::has_inputs_connected(const TypedArray<StringName>& inputs) const {
    for (uint i = 0; i < inputs.size(); i++) {
        if (get_connected_resource(inputs[i]) == nullptr) { return false; }
    }
    return true;
}

StringName GaeaNodeResource::connection_idx_to_arg_name(const int idx) const {
    if (idx < 0) { return ""; }

    TypedArray<StringName> arguments_list = get_arguments_list();
    TypedArray<StringName> arguments_with_inputs;
    for (uint i = 0; i < arguments_list.size(); i++) {
        if (has_input_slot(arguments_list[i])) { arguments_with_inputs.append(arguments_list[i]); }
    }
    return arguments_with_inputs.size() <= idx ? "" : arguments_with_inputs[idx];
}

void GaeaNodeResource::register_connection(const int from_node, const int from_port, const int to_port) {
    Dictionary dict;
    dict.set("from_node", from_node);
    dict.set("from_port", from_port);
    dict.set("to_node", id);
    dict.set("to_port", to_port);
    connections.append(dict);
}

void GaeaNodeResource::set_connections(const TypedArray<Dictionary>& p_connections) {
    connections = p_connections;
}

TypedArray<Dictionary> GaeaNodeResource::get_connections() const {
    return connections;
}

bool GaeaNodeResource::is_available() const {
    return true;
}

Dictionary GaeaNodeResource::get_custom_save_data() const {
    return {};
}

void GaeaNodeResource::load_save_data(const Dictionary data) {
    salt = data.get("salt", 0);

    Dictionary saved_args = data.get("arguments", Dictionary());
    Array keys = saved_args.keys();

    arguments.clear();
    for (uint i = 0; i < keys.size(); i++) {
        arguments.insert(keys[i], saved_args.get(keys[i], nullptr));
    }
}

bool GaeaNodeResource::has_documentation_button() const {
    return true;
}

Ref<PackedScene> GaeaNodeResource::get_scene() const {
    ResourceLoader* resource_loader = ResourceLoader::get_singleton();
    return resource_loader->load("uid://b7e2d15kxt2im");
}

Ref<GDScript> GaeaNodeResource::get_scene_script() const {
    return nullptr;
}

void GaeaNodeResource::set_graph(const Ref<Resource>& p_graph) {
    graph = p_graph;
}

Ref<Resource> GaeaNodeResource::get_graph() const {
    return graph;
}

void GaeaNodeResource::set_salt(const int value) {
    salt = value;
}

int GaeaNodeResource::get_salt() const {
    return salt;
}

void GaeaNodeResource::set_id(const int value) {
    id = value;
}

int GaeaNodeResource::get_id() const {
    return id;
}

bool GaeaNodeResource::is_valid_node_resource(const String class_name) {
    if (class_name.is_empty()) { return false; }
    if (class_name.begins_with("uid://")) {
        ResourceUID* resource_uid = ResourceUID::get_singleton();
        if (!resource_uid->has_id(resource_uid->text_to_id(class_name))) { return false; }
    } else {
        return ClassDB::is_parent_class(class_name, "GaeaNodeResource") && class_name != "GaeaNodeCustom";
    }
    ResourceLoader* resource_loader = ResourceLoader::get_singleton();
    if (!resource_loader->exists(class_name)) { return false; }

    Ref<GDScript> script = resource_loader->load(class_name);
    if (!script.is_valid()) { return false; }
    if (script->is_abstract()) { return false; }
    if (!script->is_tool()) { return false; }
    if (!script->can_instantiate()) { return false; }

    return true;
}

// ======================== GaeaNodeCustom ==================================

void GaeaNodeCustom::_bind_methods() {
    GDVIRTUAL_BIND(_get_data, "output_port", "pouch");
    GDVIRTUAL_BIND(_get_tree_items);
    GDVIRTUAL_BIND(_get_seed, "pouch");
    GDVIRTUAL_BIND(_get_title);
    GDVIRTUAL_BIND(_get_description)
    GDVIRTUAL_BIND(_get_category)
    GDVIRTUAL_BIND(_get_title_color);
    GDVIRTUAL_BIND(_get_type);
    GDVIRTUAL_BIND(_get_arguments_list)
    GDVIRTUAL_BIND(_get_argument_type, "arg_name");
    GDVIRTUAL_BIND(_get_argument_default_value, "arg_name");
    GDVIRTUAL_BIND(_get_argument_display_name, "arg_name");
    GDVIRTUAL_BIND(_get_argument_description, "arg_name");
    GDVIRTUAL_BIND(_get_argument_hint, "arg_name");
    GDVIRTUAL_BIND(_has_argument_editor, "arg_name");
    GDVIRTUAL_BIND(_has_input_slot, "arg_name");
    GDVIRTUAL_BIND(_get_required_arguments);
    GDVIRTUAL_BIND(_get_output_ports_list);
    GDVIRTUAL_BIND(_get_output_port_type, "output_name");
    GDVIRTUAL_BIND(_get_output_port_display_name, "output_name");
    GDVIRTUAL_BIND(_get_output_port_description, "output_name");
    GDVIRTUAL_BIND(_get_overridden_output_port_idx, "output_name");
    GDVIRTUAL_BIND(_is_available);
    GDVIRTUAL_BIND(_get_custom_save_data);
    GDVIRTUAL_BIND(_load_additional_save_data, "data");
    GDVIRTUAL_BIND(_has_documentation_button);
    GDVIRTUAL_BIND(_get_scene);
    GDVIRTUAL_BIND(_get_scene_script);
}

Variant GaeaNodeCustom::get_data(const StringName& output_port, const Ref<GaeaGenerationPouch>& pouch) {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_data), Variant());
    Variant ret;
    GDVIRTUAL_CALL(_get_data, output_port, pouch, ret);
    return ret;
}

TypedArray<Ref<GaeaNodeTreeItem>> GaeaNodeCustom::get_tree_items() const {
    TypedArray<Ref<GaeaNodeTreeItem>> ret = GaeaNodeResource::get_tree_items();
    GDVIRTUAL_CALL(_get_tree_items, ret);
    return ret;
}

Ref<GaeaNodeTreeItem> GaeaNodeCustom::get_default_tree_item() const {
    Ref<GaeaNodeTreeItem> tree_item = GaeaNodeResource::get_default_tree_item();
    ResourceUID* resource_uid = ResourceUID::get_singleton();
    ResourceLoader* resource_loader = ResourceLoader::get_singleton();
    String id = resource_uid->id_to_text(resource_loader->get_resource_uid(((Ref<GDScript>) get_script())->get_path()));
    tree_item->set_class_name(id);
    return tree_item;
}

int GaeaNodeCustom::get_seed(const Ref<GaeaGenerationPouch> pouch) const {
    int ret = GaeaNodeResource::get_seed(pouch);
    GDVIRTUAL_CALL(_get_seed, pouch, ret);
    return ret;
}

String GaeaNodeCustom::get_title() const {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_title), "");
    String ret;
    GDVIRTUAL_CALL(_get_title, ret);
    return ret;
}

String GaeaNodeCustom::get_description() const {
    String ret = GaeaNodeResource::get_description();
    GDVIRTUAL_CALL(_get_description, ret);
    return ret;
}

String GaeaNodeCustom::get_category() const {
    String ret = "Addons";
    GDVIRTUAL_CALL(_get_category, ret);
    return ret;
}

Color GaeaNodeCustom::get_title_color() const {
    Color ret = GaeaNodeResource::get_title_color();
    GDVIRTUAL_CALL(_get_title_color, ret);
    return ret;
}

GaeaValue::ArgType GaeaNodeCustom::get_type() const {
    GaeaValue::ArgType ret = GaeaNodeResource::get_type();
    GDVIRTUAL_CALL(_get_type, ret);
    return ret;
}

TypedArray<StringName> GaeaNodeCustom::get_arguments_list() const {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_arguments_list), TypedArray<StringName>());
    TypedArray<StringName> ret;
    GDVIRTUAL_CALL(_get_arguments_list, ret);
    return ret;
}

GaeaValue::ArgType GaeaNodeCustom::get_argument_type(const StringName& arg_name) const {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_argument_type), GaeaValue::ARG_TYPE_NIL);
    GaeaValue::ArgType ret;
    GDVIRTUAL_CALL(_get_argument_type, arg_name, ret);
    return ret;
}

Variant GaeaNodeCustom::get_argument_default_value(const StringName& arg_name) const {
    Variant ret = GaeaNodeResource::get_argument_default_value(arg_name);
    GDVIRTUAL_CALL(_get_argument_default_value, arg_name, ret);
    return ret;
}

String GaeaNodeCustom::get_argument_display_name(const StringName& arg_name) const {
    String ret = GaeaNodeResource::get_argument_display_name(arg_name);
    GDVIRTUAL_CALL(_get_argument_display_name, arg_name, ret);
    return ret;
}

String GaeaNodeCustom::get_argument_description(const StringName& arg_name) const {
    String ret = GaeaNodeResource::get_argument_description(arg_name);
    GDVIRTUAL_CALL(_get_argument_description, arg_name, ret);
    return ret;
}

Dictionary GaeaNodeCustom::get_argument_hint(const StringName& arg_name) const {
    Dictionary ret = GaeaNodeResource::get_argument_hint(arg_name);
    GDVIRTUAL_CALL(_get_argument_hint, arg_name, ret);
    return ret;
}

bool GaeaNodeCustom::has_argument_editor(const StringName& arg_name) const {
    bool ret = GaeaNodeResource::has_argument_editor(arg_name);
    GDVIRTUAL_CALL(_has_argument_editor, arg_name, ret);
    return ret;
}

bool GaeaNodeCustom::has_input_slot(const StringName& arg_name) const {
    bool ret = true;
    GDVIRTUAL_CALL(_has_input_slot, arg_name, ret);
    return ret && GaeaValue::is_wireable(get_argument_type(arg_name));
}

TypedArray<StringName> GaeaNodeCustom::get_required_arguments() const {
    TypedArray<StringName> ret = GaeaNodeResource::get_required_arguments();
    GDVIRTUAL_CALL(_get_required_arguments, ret);
    return ret;
}

TypedArray<StringName> GaeaNodeCustom::get_output_ports_list() const {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_output_ports_list), TypedArray<StringName>());
    TypedArray<StringName> ret;
    GDVIRTUAL_CALL(_get_output_ports_list, ret);
    return ret;
}

GaeaValue::ArgType GaeaNodeCustom::get_output_port_type(const StringName& output_name) const {
    ERR_FAIL_COND_V(!GDVIRTUAL_IS_OVERRIDDEN(_get_output_port_type), GaeaValue::ARG_TYPE_NIL);
    GaeaValue::ArgType ret;
    GDVIRTUAL_CALL(_get_output_port_type, output_name, ret);
    return ret;
}

String GaeaNodeCustom::get_output_port_display_name(const StringName& output_name) const {
    String ret = GaeaNodeResource::get_output_port_display_name(output_name);
    GDVIRTUAL_CALL(_get_output_port_display_name, output_name, ret);
    return ret;
}

String GaeaNodeCustom::get_output_port_description(const StringName& output_name) const {
    String ret = GaeaNodeResource::get_output_port_description(output_name);
    GDVIRTUAL_CALL(_get_output_port_description, output_name, ret);
    return ret;
}

int GaeaNodeCustom::get_overridden_output_port_idx(const StringName& output_name) const {
    int ret = GaeaNodeResource::get_overridden_output_port_idx(output_name);
    GDVIRTUAL_CALL(_get_overridden_output_port_idx, output_name, ret);
    return ret;
}

bool GaeaNodeCustom::is_available() const {
    bool ret = GaeaNodeResource::is_available();
    GDVIRTUAL_CALL(_is_available, ret);
    return ret;
}

Dictionary GaeaNodeCustom::get_custom_save_data() const {
    Dictionary ret = GaeaNodeResource::get_custom_save_data();
    GDVIRTUAL_CALL(_get_custom_save_data, ret);
    return ret;
}

void GaeaNodeCustom::load_save_data(const Dictionary data) {
    GaeaNodeResource::load_save_data(data);
    GDVIRTUAL_CALL(_load_additional_save_data, data);
}

bool GaeaNodeCustom::has_documentation_button() const {
    bool ret = GaeaNodeResource::has_documentation_button();
    GDVIRTUAL_CALL(_has_documentation_button, ret);
    return ret;
}

Ref<PackedScene> GaeaNodeCustom::get_scene() const {
    Ref<PackedScene> ret = GaeaNodeResource::get_scene();
    GDVIRTUAL_CALL(_get_scene, ret);
    return ret;
}

Ref<GDScript> GaeaNodeCustom::get_scene_script() const {
    Ref<GDScript> ret = GaeaNodeResource::get_scene_script();
    GDVIRTUAL_CALL(_get_scene_script, ret);
    return ret;
}
