#include "Player.h"

using namespace minecraft;

void Player::bind_camera(godot::Camera3D* new_camera){
    camera = new_camera;
}

void Player::tick(){
    if(camera != nullptr){
        camera->set_global_position(position);
    }
}