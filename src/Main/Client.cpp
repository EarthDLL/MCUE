#include "Client.h"
#include "Level/Chunk/ChunkManager.h"
#include "Tool/Tool.h"
#include "Level/World.h"
#include "Tool/SettingGetter.h"
#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/environment.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/world_environment.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/variant/string.hpp"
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

Client::Client(World* _world){
    world = _world;
}

Client::~Client(){

}


void Client::start(){
    
}

void Client::_ready(){
    auto default_di = world -> get_default_dimension();
    if(default_di == nullptr){return;}
    
    //全局环境
    auto raw_res = LOAD(godot::SettingGetter::get_setting<godot::String>(godot::String(("minecraft/" + default_di -> get_id() + "/environment").data()) , "?"));
    godot::Ref<godot::Environment> env = raw_res;
    if(env.is_valid()){
        godot::WorldEnvironment* world_env = memnew(godot::WorldEnvironment);
        world_env->set_environment(env);
        add_child(world_env);
    }
}

}