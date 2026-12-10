
#include "World.h"
#include "Blocks/BlockManager.h"
#include "Chunk/ChunkManager.h"
#include "Render/RenderManager.h"
#include "Resource/ResManager.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/variant/callable_method_pointer.hpp"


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
    
}

void World::_enter_tree(){
    load_thread = memnew(godot::Thread);
    load_thread -> start(callable_mp(this , &World::load));
}

void World::load(){
    ResManager* RSM = ResManager::get_singleton();
    if(RSM != nullptr){RSM->load_resources();}

    BlockManager* BM = BlockManager::get_singleton();
    if(BM != nullptr){BM -> initialize_block_infos();}

    //服务端
    Dimension* overworld = memnew(Dimension("minecraft:overworld" , "overworld" , true));
    call_deferred("add_child" , overworld);
    dimensions.emplace_back(overworld);
    
}

void World::_bind_methods(){

}