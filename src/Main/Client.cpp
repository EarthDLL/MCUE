#include "Client.h"
#include "Level/Chunk/ChunkManager.h"
#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/vector2.hpp"

namespace minecraft{
    
RenderManager* Client::get_render_manager(){
    return render_manager;
}

godot::Camera3D* Client::get_camera(){
    return camera;
}

bool Client::set_camera(godot::Camera3D* new_camera){
    if(new_camera == nullptr){return false;}
    camera = new_camera;
    return true;
}


void Client::_bind_methods(){
}

Client::Client(){

}

Client::~Client(){

}


void Client::start(){
    
}

void Client::_ready(){

}

}