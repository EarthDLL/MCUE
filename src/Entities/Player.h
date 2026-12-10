#pragma once

#include "Entity.h"
#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"

using namespace minecraft;

class Player : public Entity{

    protected:
        godot::Camera3D* camera;
    public:
        void bind_camera(godot::Camera3D* new_camera);
        void tick() override;
    
};