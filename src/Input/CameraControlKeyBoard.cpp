#include "CameraControlKeyBoard.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/input.hpp"
#include "godot_cpp/classes/input_event_mouse_motion.hpp"
#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/variant/vector2.hpp"

using namespace minecraft;

CameraControlKeyBoard::CameraControlKeyBoard(){
    get_base_speed();
}

void CameraControlKeyBoard::_bind_methods(){

}

void CameraControlKeyBoard::_unhandled_input(const godot::Ref<godot::InputEvent>& p_event){
    godot::Ref<godot::InputEventMouseMotion> event = godot::Object::cast_to<godot::InputEventMouseMotion>(p_event.ptr());
    if(event.is_null()){return;}
    
    total_rotation += event -> get_relative();
}

Vector3 CameraControlKeyBoard::get_rotation_vector(){
    Vector3 vector = Vector3();
    vector.x -= total_rotation.y;
    vector.y -= total_rotation.x;
    
    total_rotation = godot::Vector2();

    return vector.normalized();
}

Vector3 CameraControlKeyBoard::get_move_vector(Basis basis){
    godot::Input* INPUT = godot::Input::get_singleton();

    godot::Vector2 direction = godot::Vector2(
        INPUT -> is_key_pressed(godot::KEY_D) - INPUT -> is_key_pressed(godot::KEY_A),
        INPUT -> is_key_pressed(godot::KEY_S) - INPUT -> is_key_pressed(godot::KEY_W)
    );

    Vector3 vec = basis.xform(Vector3(direction.x , 0 , direction.y));
    vec.y = INPUT -> is_key_pressed(godot::KEY_SPACE) - INPUT -> is_key_pressed(godot::KEY_SHIFT);
    return vec.normalized() * base_speed;
}