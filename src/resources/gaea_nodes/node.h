#pragma once

#include "../generation_pouch.h"
#include "../value.h"
#include "godot_cpp/classes/gd_script.hpp"
#include "godot_cpp/core/gdvirtual.gen.inc"
#include "godot_cpp/variant/dictionary.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/string_name.hpp"
#include "godot_cpp/variant/typed_array.hpp"

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/variant/variant.hpp>

namespace godot {
    class GaeaNodeTreeItem : public RefCounted {
        GDCLASS(GaeaNodeTreeItem, RefCounted)

    private:
        String title;
        StringName class_name;
        String description;
        AHashMap<StringName, Variant> default_value_overrides;
        Ref<Texture2D> icon;
        TypedArray<int> input_types;
        TypedArray<int> output_types;

    protected:
        static void _bind_methods();

    public:
        static Ref<GaeaNodeTreeItem> create(const String& p_title, const StringName& p_class_name, const Ref<Texture2D>& p_icon);

        void set_title(const String& p_title);
        String get_title() const;

        void set_class_name(const StringName& p_class_name);
        StringName get_class_name() const;

        void set_description(const String& p_description);
        String get_description() const;

        void set_icon(const Ref<Texture2D>& p_icon);
        Ref<Texture2D> get_icon() const;

        void set_input_types(const TypedArray<int>& p_input_types);
        TypedArray<int> get_input_types() const;
        void set_output_types(const TypedArray<int>& p_output_types);
        TypedArray<int> get_output_types() const;

        void add_default_value_override(const StringName& arg_name, const Variant& value);
        void remove_default_value_override(const StringName& arg_name, const Variant& value);
        Dictionary get_default_value_overrides() const;
    };

    class GaeaNodeResource : public Resource {
        GDCLASS(GaeaNodeResource, Resource)

    private:
        HashMap<StringName, Variant> default_value_overrides;
        HashMap<StringName, Variant> arguments;
        TypedArray<Dictionary> connections;
        Ref<Resource> graph;// TODO: Implement GaeaGraph in C.
        int salt;
        int id;

    protected:
        static void _bind_methods();

        virtual bool use_caching(const StringName& output_port) const;

        Ref<GaeaNodeResource> get_connected_resource(const StringName& arg_name) const;
        Dictionary get_argument_connection(const StringName& arg_name) const;

        void define_rng(const Ref<GaeaGenerationPouch>& pouch) const;

    public:
        enum DocumentationSection {
            SECTION_TITLE,
            SECTION_DESCRIPTION,
            SECTION_ARGUMENTS,
            SECTION_OUTPUTS
        };

        static bool is_valid_node_resource(const String class_name);

        Variant get_arg(const StringName& arg_name, const Ref<GaeaGenerationPouch>& pouch) const;
        Variant get_arg_safe(const StringName& arg_name, GaeaValue::ArgType type, const Variant& default_value);
        virtual Variant get_data(const StringName& output_port, const Ref<GaeaGenerationPouch>& pouch) = 0;
        Dictionary traverse(const StringName& output_port, const Ref<GaeaGenerationPouch>& pouch);

        virtual int get_seed(const Ref<GaeaGenerationPouch> pouch) const;

        void notify_added_to_graph();
        void notify_removed_from_graph();

        void notify_arguments_list_changed();
        void notify_argument_hint_changed(const StringName& arg_name);

        void add_default_value_override(const StringName& arg_name, const Variant& value);
        void remove_default_value_override(const StringName& arg_name);
        Variant get_default_value_override(const StringName& arg_name) const;

        virtual TypedArray<Ref<GaeaNodeTreeItem>> get_tree_items() const;
        virtual Ref<GaeaNodeTreeItem> get_default_tree_item() const;

        virtual String get_title() const = 0;
        virtual String get_description() const;
        virtual String get_category() const = 0;
        virtual String get_extra_documentation(const DocumentationSection section) const;
        virtual Color get_title_color() const;

        virtual GaeaValue::ArgType get_type() const;

        virtual TypedArray<StringName> get_arguments_list() const = 0;
        virtual GaeaValue::ArgType get_argument_type(const StringName& arg_name) const = 0;
        virtual Variant get_argument_default_value(const StringName& arg_name) const;
        virtual String get_argument_display_name(const StringName& arg_name) const;
        virtual String get_argument_description(const StringName& arg_name) const;
        virtual Dictionary get_argument_hint(const StringName& arg_name) const;
        virtual bool has_argument_editor(const StringName& arg_name) const;
        virtual bool has_input_slot(const StringName& arg_name) const;
        void set_argument_value(const StringName& arg_name, const Variant& value);
        virtual TypedArray<StringName> get_required_arguments() const;

        virtual TypedArray<StringName> get_output_ports_list() const = 0;
        virtual GaeaValue::ArgType get_output_port_type(const StringName& output_name) const = 0;
        virtual String get_output_port_display_name(const StringName& output_name) const;
        virtual String get_output_port_description(const StringName& output_name) const;
        virtual int get_overridden_output_port_idx(const StringName& output_name) const;

        int output_name_to_connection_idx(const StringName& output_name) const;
        StringName connection_idx_to_output_name(const int idx) const;
        bool has_inputs_connected(const TypedArray<StringName>& inputs) const;
        StringName connection_idx_to_arg_name(const int idx) const;

        void register_connection(const int from_node, const int from_port, const int to_port);
        void set_connections(const TypedArray<Dictionary>& p_connections);
        TypedArray<Dictionary> get_connections() const;

        virtual bool is_available() const;

        virtual Dictionary get_custom_save_data() const;
        virtual void load_save_data(const Dictionary data);

        virtual bool has_documentation_button() const;

        virtual Ref<PackedScene> get_scene() const;
        virtual Ref<GDScript> get_scene_script() const;

        void set_graph(const Ref<Resource>& p_graph);// TODO: Implement GaeaGraph.
        Ref<Resource> get_graph() const;

        void set_salt(const int value);
        int get_salt() const;

        void set_id(const int value);
        int get_id() const;
    };

}// namespace godot

VARIANT_ENUM_CAST(GaeaNodeResource::DocumentationSection);

namespace godot {
    class GaeaNodeCustom : public GaeaNodeResource {
        GDCLASS(GaeaNodeCustom, GaeaNodeResource)

    public:
        virtual Variant get_data(const StringName& output_port, const Ref<GaeaGenerationPouch>& pouch) override;

        virtual TypedArray<Ref<GaeaNodeTreeItem>> get_tree_items() const override;
        virtual Ref<GaeaNodeTreeItem> get_default_tree_item() const override;
        virtual int get_seed(const Ref<GaeaGenerationPouch> pouch) const override;
        virtual String get_title() const override;
        virtual String get_description() const override;
        virtual String get_category() const override;
        virtual Color get_title_color() const override;

        virtual GaeaValue::ArgType get_type() const override;

        virtual TypedArray<StringName> get_arguments_list() const override;
        virtual GaeaValue::ArgType get_argument_type(const StringName& arg_name) const override;
        virtual Variant get_argument_default_value(const StringName& arg_name) const override;
        virtual String get_argument_display_name(const StringName& arg_name) const override;
        virtual String get_argument_description(const StringName& arg_name) const override;
        virtual Dictionary get_argument_hint(const StringName& arg_name) const override;
        virtual bool has_argument_editor(const StringName& arg_name) const override;
        virtual bool has_input_slot(const StringName& arg_name) const override;
        virtual TypedArray<StringName> get_required_arguments() const override;

        virtual TypedArray<StringName> get_output_ports_list() const override;
        virtual GaeaValue::ArgType get_output_port_type(const StringName& output_name) const override;
        virtual String get_output_port_display_name(const StringName& output_name) const override;
        virtual String get_output_port_description(const StringName& output_name) const override;
        virtual int get_overridden_output_port_idx(const StringName& output_name) const override;

        virtual bool is_available() const override;

        virtual Dictionary get_custom_save_data() const override;
        virtual void load_save_data(const Dictionary data) override;

        virtual bool has_documentation_button() const override;

        virtual Ref<PackedScene> get_scene() const override;
        virtual Ref<GDScript> get_scene_script() const override;

    protected:
        static void _bind_methods();

        GDVIRTUAL2RC_REQUIRED(Variant, _get_data, StringName, Ref<GaeaGenerationPouch>)
        GDVIRTUAL0RC(TypedArray<Ref<GaeaNodeTreeItem>>, _get_tree_items)
        GDVIRTUAL1RC(int, _get_seed, Ref<GaeaGenerationPouch>)
        GDVIRTUAL0RC_REQUIRED(String, _get_title)
        GDVIRTUAL0RC(String, _get_description)
        GDVIRTUAL0RC(String, _get_category)
        GDVIRTUAL0RC(Color, _get_title_color)
        GDVIRTUAL0RC(GaeaValue::ArgType, _get_type)
        GDVIRTUAL0RC_REQUIRED(TypedArray<StringName>, _get_arguments_list)
        GDVIRTUAL1RC_REQUIRED(GaeaValue::ArgType, _get_argument_type, StringName)
        GDVIRTUAL1RC(Variant, _get_argument_default_value, StringName)
        GDVIRTUAL1RC(String, _get_argument_display_name, StringName)
        GDVIRTUAL1RC(String, _get_argument_description, StringName)
        GDVIRTUAL1RC(Dictionary, _get_argument_hint, StringName)
        GDVIRTUAL1RC(bool, _has_argument_editor, StringName)
        GDVIRTUAL1RC(bool, _has_input_slot, StringName)
        GDVIRTUAL0RC(TypedArray<StringName>, _get_required_arguments)
        GDVIRTUAL0RC_REQUIRED(TypedArray<StringName>, _get_output_ports_list)
        GDVIRTUAL1RC_REQUIRED(GaeaValue::ArgType, _get_output_port_type, StringName)
        GDVIRTUAL1RC(String, _get_output_port_display_name, StringName)
        GDVIRTUAL1RC(String, _get_output_port_description, StringName)
        GDVIRTUAL1RC(int, _get_overridden_output_port_idx, StringName)
        GDVIRTUAL0RC(bool, _is_available)
        GDVIRTUAL0RC(Dictionary, _get_custom_save_data)
        GDVIRTUAL1C(_load_additional_save_data, Dictionary)
        GDVIRTUAL0RC(bool, _has_documentation_button)
        GDVIRTUAL0RC(Ref<PackedScene>, _get_scene)
        GDVIRTUAL0RC(Ref<GDScript>, _get_scene_script)
    };

}// namespace godot
