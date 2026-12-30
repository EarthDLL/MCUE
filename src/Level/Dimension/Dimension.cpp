#include "Dimension.h"
#include "Level/World.h"
#include "Level/Chunk/ChunkManager.h"
#include "DimensionInfo.h"
#include "Tool/Tool.h"
#include "godot_cpp/core/memory.hpp"

using namespace minecraft;

Dimension::Dimension(World* _world,godot::Ref<DimensionInfo> info , uint8_t p_id)
    :strid(info -> get_id().utf8().get_data())  , is_default(info -> get_default()) , world(_world) , id(p_id){
        if(is_default){
            world -> set_default_dimension(this);
        }
    this -> info = info;
}

Dimension::Dimension(){
    WARN("Dimension Should not be construct directly!")
}
Dimension::~Dimension(){
    
}

ChunkManager* Dimension::get_chunk_manager(){
    return chunk_manager;
}

godot::Ref<DimensionInfo> Dimension::get_dimension_info() const{
    return info;
}

void Dimension::_ready(){
    if(info.is_null()){return;}
    
    chunk_manager = memnew(ChunkManager(info));
    call_deferred("add_child" , chunk_manager);

    entity_manager = memnew(EntityManager(this));
    call_deferred("add_child" , entity_manager);

}

void Dimension::_bind_methods(){

}

World* Dimension::get_world(){
    return world;
}

std::string Dimension::get_id(){
    return strid;
}
