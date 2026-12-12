#include "ChunkManager.h"
#include "Chunk.h"
#include "Tool/SettingGetter.h"
#include "ChunkSection.h"
#include "Tool/Tool.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/project_settings.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace minecraft{

Time* ChunkManager::TIME = nullptr;
Engine* ChunkManager::ENGINE = nullptr;

void ChunkManager::_bind_methods(){}

ChunkManager::ChunkManager(godot::Ref<DimensionInfo> info) :empty_section(){

    map_noise = LOAD(info -> get_noise());
    if(map_noise.is_valid()){
        is_loaded = true;
    }else{
        WARN("MapNoise Cannot be Loaded!")
    }

    
    base_line_height = info -> get_base_line();
    chunk_height = info -> get_height();

    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> register_singleton("ChunkManager",this);
    }

    TIME = Time::get_singleton();
    ENGINE = Engine::get_singleton();
}

ChunkManager::ChunkManager(){
    WARN("Dimension Should not be construct directly!")
}

ChunkManager::~ChunkManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("ChunkManager");
    }
}

ChunkSection* ChunkManager::get_empty_section(){
    return &empty_section;
}

void ChunkManager::set_base_line_height( int new_height ){
    base_line_height = new_height;
};

void ChunkManager::set_chunk_height(uint16_t new_height){
    new_height -= new_height % 16;
    if(new_height <= 0){return;}
    chunk_height = new_height;
};

godot::Ref<Noise> ChunkManager::get_noise(){
    return map_noise;
}

void ChunkManager::generate_chunk(Vector2i id){
    if(map_noise.is_null() || chunk_count > max_chunk_count){return;}

    chunk_map.emplace(id , std::make_unique<Chunk>(chunk_height));
    chunk_map[id] -> init(id , map_noise);
    chunk_states[id].loaded = true;
    chunk_count++;
}

void ChunkManager::delete_chunk(Vector2i index){
    chunk_map.erase(index);
    chunk_count --;
}

void ChunkManager::ticket(Vector2i chunk_id ,int ttl){
    std::lock_guard<std::mutex> lock(map_lock);
    chunk_states[chunk_id].ticket_time = std::max(chunk_states[chunk_id].ticket_time , int(TIME -> get_ticks_msec()) + ttl);
}

void ChunkManager::check_chunks(){
    std::lock_guard<std::mutex> lock(map_lock);
    for(auto it = chunk_states.begin() ; it != chunk_states.end() ; ){
        if(it -> second.loaded && it -> second.ticket_time < TIME -> get_ticks_msec() && it -> second.locks == 0){
            delete_chunk(it -> first);
            //UtilityFunctions::print("unload!" , it -> first);
            it = chunk_states.erase(it);
        }else if(it -> second.loaded == false){
            generate_chunk(it -> first);
            //UtilityFunctions::print("load!" , it -> first);
            ++it;
        }else{
            ++it;
        }
    }
}

void ChunkManager::_physics_process(double p_delta){
    if(!is_loaded){return;}
    if(ENGINE -> get_physics_frames() % 30 != 0){return;}

    check_chunks();
    
    //UtilityFunctions::print("Chunk Count:" , chunk_count);
}

uint16_t ChunkManager::get_chunk_count(){
    return chunk_count;
}

Chunk* ChunkManager::get_pin_chunk_ptr(Vector2i index,short symbol){
    std::lock_guard<std::mutex> lock(map_lock);
    if(chunk_map.find(index) == chunk_map.end()){return nullptr;}
    auto result = chunk_states.find(index);
    if(result != chunk_states.end()){
        result -> second.locks |= (uint32_t(1) << symbol);
    }
    return chunk_map[index].get();
}

bool ChunkManager::is_chunk_loaded(Vector2i index){
    return chunk_states[index].loaded;
}

void ChunkManager::unpin_chunk(Vector2i index,short symbol){
    std::lock_guard<std::mutex> lock(map_lock);
    auto result = chunk_states.find(index);
    if(result != chunk_states.end()){
        result -> second.locks &= ~(uint32_t(1) << symbol);
    }
};

bool ChunkManager::is_chunk_pinned(Vector2i index){
    std::lock_guard<std::mutex> lock(map_lock);
	auto result = chunk_states.find(index);
    if(result != chunk_states.end()){
        return result -> second.locks > 0;
    }
    return false;
};

void ChunkManager::_ready(){
    
}

}