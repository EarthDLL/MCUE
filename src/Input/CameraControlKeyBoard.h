#pragma once

#include "CameraControl.h"
#include "godot_cpp/classes/input_event.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/wrapped.hpp"

namespace minecraft{
    class CameraControlKeyBoard : public CameraControl{
        GDCLASS(CameraControlKeyBoard , CameraControl)
        protected:
            godot::Vector2 total_rotation = godot::Vector2();
        public:
            static void _bind_methods();
            CameraControlKeyBoard();
            ~CameraControlKeyBoard() = default ;
            Vector3 get_move_vector(Basis basis) override;
            Vector3 get_rotation_vector() override;
            void _unhandled_input(const godot::Ref<godot::InputEvent>& event) override;
    };
}