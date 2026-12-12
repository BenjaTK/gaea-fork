
#include "resources/generation_pouch.h"

#include "generation_settings.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/dictionary.hpp"
#include "godot_cpp/variant/variant.hpp"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void GaeaGenerationPouch::_bind_methods() {
    ClassDB::bind_static_method("GaeaGenerationPouch", D_METHOD("create", "settings", "area"), &GaeaGenerationPouch::create);

    ClassDB::bind_method(D_METHOD("cancel"), &GaeaGenerationPouch::cancel);
    ClassDB::bind_method(D_METHOD("is_cancelled"), &GaeaGenerationPouch::is_cancelled);
    ClassDB::bind_method(D_METHOD("set_area", "area"), &GaeaGenerationPouch::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &GaeaGenerationPouch::get_area);
    ClassDB::bind_method(D_METHOD("set_priority", "priority"), &GaeaGenerationPouch::set_priority);
    ClassDB::bind_method(D_METHOD("get_priority"), &GaeaGenerationPouch::get_priority);
    ClassDB::bind_method(D_METHOD("set_settings", "settings"), &GaeaGenerationPouch::set_settings);
    ClassDB::bind_method(D_METHOD("get_settings"), &GaeaGenerationPouch::get_settings);
    ClassDB::bind_method(D_METHOD("set_rng", "node", "rng"), &GaeaGenerationPouch::set_rng);
    ClassDB::bind_method(D_METHOD("get_rng", "node"), &GaeaGenerationPouch::get_rng);
    ClassDB::bind_method(D_METHOD("set_cache", "node", "output_port", "data"), &GaeaGenerationPouch::set_cache);
    ClassDB::bind_method(D_METHOD("get_cache", "node", "output_port"), &GaeaGenerationPouch::get_cache);
    ClassDB::bind_method(D_METHOD("clear_cache", "node"), &GaeaGenerationPouch::clear_cache);
    ClassDB::bind_method(D_METHOD("clear_all_cache"), &GaeaGenerationPouch::clear_all_cache);
    ClassDB::bind_method(D_METHOD("has_cache", "node", "output_port"), &GaeaGenerationPouch::has_cache);

    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "cancelled"), "", "is_cancelled");
    ADD_PROPERTY(PropertyInfo(Variant::AABB, "area"), "set_area", "get_area");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "priority", PROPERTY_HINT_RESOURCE_TYPE, "GaeaGenerationPriority"), "set_priority", "get_priority");
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "settings", PROPERTY_HINT_RESOURCE_TYPE, "GaeaGenerationSettings"), "set_settings", "get_settings");
}

void GaeaGenerationPouch::cancel() {
    cancelled = true;
}

bool GaeaGenerationPouch::is_cancelled() const {
    return cancelled;
}

void GaeaGenerationPouch::set_area(const AABB& p_area) {
    area = p_area;
}

AABB GaeaGenerationPouch::get_area() const {
    return area;
}

void GaeaGenerationPouch::set_priority(const Ref<GaeaGenerationPriority>& p_priority) {
    priority = p_priority;
}

Ref<GaeaGenerationPriority> GaeaGenerationPouch::get_priority() const {
    return priority;
}

void GaeaGenerationPouch::set_settings(const Ref<GaeaGenerationSettings>& p_settings) {
    settings = p_settings;
}

Ref<GaeaGenerationSettings> GaeaGenerationPouch::get_settings() const {
    return settings;
}

void GaeaGenerationPouch::set_rng(const Ref<Resource>& node, const Ref<RandomNumberGenerator>& rng) {
    rngs.insert(node, rng);
}

Ref<RandomNumberGenerator> GaeaGenerationPouch::get_rng(const Ref<Resource>& node) const {
    return rngs.has(node) ? rngs.get(node) : nullptr;
}

void GaeaGenerationPouch::set_cache(const Ref<Resource>& node, const StringName& output_port, const Variant& data) {
    if (!cache.has(node)) { cache.insert(node, AHashMap<StringName, Variant>()); }
    cache.get(node).insert(output_port, data);
}

Variant GaeaGenerationPouch::get_cache(const Ref<Resource>& node, const StringName& output_port) const {
    return has_cache(node, output_port) ? cache.get(node).get(output_port) : Variant();
}

void GaeaGenerationPouch::clear_cache(const Ref<Resource>& node) {
    if (cache.has(node)) { cache.erase(node); }
}

void GaeaGenerationPouch::clear_all_cache() {
    cache.clear();
}

bool GaeaGenerationPouch::has_cache(const Ref<Resource>& node, const StringName& output_port) const {
    return cache.has(node) && cache.get(node).has(output_port);
}

Ref<GaeaGenerationPouch> GaeaGenerationPouch::create(const Ref<GaeaGenerationSettings>& p_settings, const AABB& p_area) {
    Ref<GaeaGenerationPouch> ref;
    ref.instantiate();
    ref->set_settings(p_settings);
    ref->set_area(p_area);
    return ref;
}
