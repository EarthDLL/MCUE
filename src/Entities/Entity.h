#pragma once

#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include <cstdint>
#include <string>

namespace minecraft{

    using Vector3 = godot::Vector3;
    using string = std::string;

    class Entity{
        protected:
            uint32_t id = 0;
            string strid = ""; 
            Vector3 position = Vector3();
            Vector3 scale = Vector3(1,1,1);
            
        public:
            static void _bind_methods();
            virtual void tick();

    };

}