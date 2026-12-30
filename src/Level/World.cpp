
#include "World.h"
#include "Blocks/BlockManager.h"
#include "Chunk/ChunkManager.h"
#include "Dimension/Dimension.h"
#include "Render/RenderManager.h"
#include "Resource/ResManager.h"
#include "Main/Client.h"
#include "Tool/Tool.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/variant/callable_method_pointer.hpp"
#include <string>


using namespace minecraft;

World::World(){
    auto ENGINE = godot::Engine::get_singleton();
    ENGINE->register_singleton("World" , this);
}

World::~World(){
    auto ENGINE = godot::Engine::get_singleton();
    ENGINE->unregister_singleton("World");
}

void World::_ready(){
    //TODO
}

void World::_enter_tree(){
    load_thread = memnew(godot::Thread);
    load_thread -> start(callable_mp(this , &World::load));
}

void World::register_dimension(godot::Ref<DimensionInfo> info){
    Dimension* di = memnew(Dimension(this , info , dimension_count++));
    call_deferred("add_child",di);
    dimensions.push_back(di);
}

Dimension* World::get_dimension(std::string id){
    for(auto di : dimensions){
        if(di->get_id() == id){
            return di;
        }
    }
    return nullptr;
}

void World::load(){
    ResManager* RSM = ResManager::get_singleton();
    if(RSM != nullptr){RSM->load_resources();}
    else{WARN("RSM was not founded!")}

    BlockManager* BM = BlockManager::get_singleton();
    if(BM != nullptr){BM -> initialize();}
    else{WARN("BM was not founded!")}


    //服务端
    for(auto info : RSM -> dimension_infos){
        register_dimension(info);
    }
    
    //客户端
    Client* client = memnew(Client(this));
    call_deferred("add_child" , client);
    
}

Dimension* World::get_default_dimension(){
    return default_dimension;
}
void World::set_default_dimension(Dimension* di){
    default_dimension = di;
}

void World::_bind_methods(){

}