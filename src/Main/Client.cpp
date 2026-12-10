#include "Client.h"
#include "Level/Chunk/ChunkManager.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/vector2.hpp"

namespace minecraft{

ChunkManager* Client::get_chunk_manager(){
    return chunk_manager;
}

RenderManager* Client::get_render_manager(){
    return render_manager;
}

void Client::set_chunk_manager(ChunkManager* m){
    chunk_manager = m;
}
void Client::set_render_manager(RenderManager* m){
    render_manager = m;
}

godot::Node3D* Client::get_player(){
    return player;
}

void Client::set_player(Node3D* p){
    player = p;
}

godot::Ref<Noise> Client::get_noise(){
    return noise;
}

void Client::set_noise(godot::Ref<Noise> new_noise){
    noise = new_noise;
}

void Client::_bind_methods(){
    ClassDB::bind_method(godot::D_METHOD("get_chunk_manager") , &Client::get_chunk_manager);
    ClassDB::bind_method(godot::D_METHOD("set_chunk_manager" , "manager") , &Client::set_chunk_manager);
    ClassDB::bind_method(godot::D_METHOD("get_render_manager") , &Client::get_render_manager);
    ClassDB::bind_method(godot::D_METHOD("set_render_manager" , "manager") , &Client::set_render_manager);
    ClassDB::bind_method(godot::D_METHOD("get_noise") , &Client::get_noise);
    ClassDB::bind_method(godot::D_METHOD("set_noise" , "noise") , &Client::set_noise);
    ClassDB::bind_method(godot::D_METHOD("get_player") , &Client::get_player);
    ClassDB::bind_method(godot::D_METHOD("set_player" , "player") , &Client::set_player);

    ADD_PROPERTY(godot::PropertyInfo(Variant::OBJECT ,"chunk_manager" , godot::PROPERTY_HINT_NODE_TYPE , "ChunkManager") , "set_chunk_manager" , "get_chunk_manager");
    ADD_PROPERTY(godot::PropertyInfo(Variant::OBJECT ,"render_manager" , godot::PROPERTY_HINT_NODE_TYPE , "RenderManager") , "set_render_manager" , "get_render_manager");
    ADD_PROPERTY(godot::PropertyInfo(Variant::OBJECT ,"noise" , godot::PROPERTY_HINT_RESOURCE_TYPE , "Noise") , "set_noise" , "get_noise");
    ADD_PROPERTY(godot::PropertyInfo(Variant::OBJECT ,"player" , godot::PROPERTY_HINT_NODE_TYPE , "Node3D") , "set_player" , "get_player");
}

Client::Client(){

}

Client::~Client(){

}


void Client::start(){
    
}

void Client::_ready(){
    /* if(chunk_manager && render_manager){
        chunk_manager -> generate_chunks(Vector3(16 , 256 , 16) , noise , 24);
        start();
    } */
    if(player){
        render_manager -> set_player(player);
    }
}

}