#pragma once

#include "generation_settings.h"
#include "godot_cpp/classes/random_number_generator.hpp"
#include "priority.h"

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/variant/variant.hpp>

namespace godot {
    class GaeaGenerationPouch : public Resource {
        GDCLASS(GaeaGenerationPouch, Resource)

    private:
        bool cancelled;
        AABB area;
        Ref<GaeaGenerationPriority> priority;
        Ref<GaeaGenerationSettings> settings;
        AHashMap<Ref<Resource>, Ref<RandomNumberGenerator>> rngs;
        AHashMap<Ref<Resource>, AHashMap<StringName, Variant>> cache;

    protected:
        static void _bind_methods();

    public:
        void cancel();
        bool is_cancelled() const;

        void set_area(const AABB& p_area);
        AABB get_area() const;

        void set_priority(const Ref<GaeaGenerationPriority>& p_priority);
        Ref<GaeaGenerationPriority> get_priority() const;

        void set_settings(const Ref<GaeaGenerationSettings>& p_settings);
        Ref<GaeaGenerationSettings> get_settings() const;

        void set_rng(const Ref<Resource>& node, const Ref<RandomNumberGenerator>& rng);
        Ref<RandomNumberGenerator> get_rng(const Ref<Resource>& node) const;

        void set_cache(const Ref<Resource>& node, const StringName& output_port, const Variant& data);
        Variant get_cache(const Ref<Resource>& node, const StringName& output_port) const;
        void clear_cache(const Ref<Resource>& node);
        void clear_all_cache();
        bool has_cache(const Ref<Resource>& node, const StringName& output_port) const;

        static Ref<GaeaGenerationPouch> create(const Ref<GaeaGenerationSettings>& p_settings, const AABB& p_area);

        GaeaGenerationPouch() { cancelled = false; }
    };
}// namespace godot
