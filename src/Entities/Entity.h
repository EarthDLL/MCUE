#pragma once

#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include <cstdint>
#include <string>

namespace minecraft{

    using Vector3 = godot::Vector3;
    using string = std::string;

    struct Entity{
        public:
            uint32_t id = 0;
            uint16_t type_id = 0;
    };

}