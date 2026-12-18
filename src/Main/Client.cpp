#include "Client.h"
#include "Level/Dimension/Dimension.h"
#include "Render/RenderManager.h"
#include "Tool/Tool.h"
#include "Level/World.h"
#include "Tool/SettingGetter.h"
#include "Input/CameraControlKeyBoard.h"
#include "Input/CameraControlScreen.h"
#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/environment.hpp"
#include "godot_cpp/classes/os.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/core/memory.hpp"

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

World* Client::get_world(){
    return world;
}

void Client::_process(double _delta){
    if(camera == nullptr || camera_control == nullptr){return;}

    camera->set_rotation(camera->get_rotation() + camera_control -> get_rotation_vector() * 0.15);
}

void Client::_physics_process(double _delta){
    camera->set_position(camera->get_position() + camera_control -> get_move_vector(camera -> get_transform().basis) * 0.8);
}

void Client::start(){
    
}

void Client::_ready(){
    if(world == nullptr){WARN("World is nullptr!") return;}

    auto default_di = world -> get_default_dimension();
    if(default_di == nullptr){WARN("Default dimension is nullprt!") return;}

    auto di_info = default_di -> get_dimension_info();
    if(di_info.is_null()){WARN("Dimension info is nullprt!") return;}

    render_manager = memnew(RenderManager);
    render_manager -> set_client(this);
    render_manager -> init_by_dimension(di_info);
    add_child(render_manager);

    camera = memnew(Camera3D);
    add_child(camera);
    render_manager->set_camera(camera);

    if(godot::OS::get_singleton() -> get_name() == "Windows"){
        camera_control = memnew(CameraControlKeyBoard);
    }else{
        camera_control = memnew(CameraControlScreen);
    }
    add_child(camera_control);
}

}