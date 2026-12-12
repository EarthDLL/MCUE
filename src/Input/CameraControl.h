#pragma once

#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/basis.hpp"
#include "godot_cpp/variant/vector3.hpp"

namespace minecraft {
    using Basis = godot::Basis;
    using Vector3 = godot::Vector3;

    class CameraControl : public godot::Node{
        GDCLASS(CameraControl , godot::Node)
        protected:
            

        public:
            CameraControl();
            virtual ~CameraControl();
            virtual Vector3 get_move_vector(Basis basis);
            virtual Vector3 get_rotation_vector();
            static void _bind_methods();
    };
}