#pragma once

#include "godot_cpp/templates/vector.hpp"
#include "godot_cpp/variant/aabb.hpp"
#include "godot_cpp/variant/vector3i.hpp"

namespace godot {
    class GaeaUtils {
    private:
        static Vector<int64_t> range(const int64_t from, const int64_t to) {
            Vector<int64_t> vec;
            if (from >= to) { return vec; }

            vec.resize(to - from);

            for (int64_t i = from; i < to; i++) {
                vec.set(i - from, i);
            }
            return vec;
        }

    public:
        static Vector<int64_t> get_axis_range(const Vector3i::Axis axis, const AABB& area) {
            switch (axis) {
                case Vector3i::AXIS_X:
                    return range(area.get_position().x, area.get_end().x);
                case Vector3i::AXIS_Y:
                    return range(area.get_position().y, area.get_end().y);
                case Vector3i::AXIS_Z:
                    return range(area.get_position().z, area.get_end().z);
            }
        }
    };
}// namespace godot
