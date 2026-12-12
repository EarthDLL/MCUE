#pragma  once

#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/variant.hpp"
#include <cstdint>
#include <string>

namespace minecraft{

using ClassDB = godot::ClassDB;
using Variant = godot::Variant;

class DimensionInfo :public godot::Resource{
    GDCLASS(DimensionInfo , godot::Resource)
    protected:
        godot::String noise_path;
        godot::String env_path;
        uint16_t height = 256;
        godot::String id = "";
        int base_line = 0;
        bool is_default = false;
    public:
        void set_noise(godot::String p_noise);
        godot::String get_noise() const;
        void set_env(godot::String p_env);
        godot::String get_env() const;
        void set_height(uint16_t p_height);
        uint16_t get_height() const;
        void set_id(godot::String p_id);
        godot::String get_id() const;
        void set_base_line(int p_base_line);
        int get_base_line() const;
        bool get_default();
        void set_default(bool p_default);

        static void _bind_methods();
};

}