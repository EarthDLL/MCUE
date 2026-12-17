#include "CameraControl.h"
#include "Tool/SettingGetter.h"

using namespace minecraft;

CameraControl::CameraControl(){
    
}

CameraControl::~CameraControl(){
    
}

Vector3 CameraControl::get_move_vector(Basis basis){
    return Vector3();
}

Vector3 CameraControl::get_rotation_vector(){
    return Vector3();
}


void CameraControl::_bind_methods(){

}

void CameraControl::get_base_speed(){
    base_speed = godot::SettingGetter::get_setting<Vector3>("minecraft/control/base_speed" , base_speed);
}