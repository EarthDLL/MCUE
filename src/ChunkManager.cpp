#include "ChunkManager.h"
#include "Chunk.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/classes/time.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <algorithm>
#include <memory>
#include <mutex>
#include <unordered_map>

Time* ChunkManager::TIME = nullptr;
Engine* ChunkManager::ENGINE = nullptr;

ChunkManager::ChunkManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> register_singleton("ChunkManager",this);
    }

    TIME = Time::get_singleton();
    ENGINE = Engine::get_singleton();
}

ChunkManager::~ChunkManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("ChunkManager");
    }
}

void ChunkManager::set_base_line_height( int new_height){
    base_line_height = new_height;
};

void ChunkManager::set_base_chunk_size(Vector3i new_size){
    new_size.x = std::max(1, new_size.x);
    new_size.z = std::max(1, new_size.z);
    new_size.y = std::max(1, new_size.y);
    base_chunk_size = new_size;
};

void ChunkManager::set_noise(Ref<Noise> n_noise){
    map_noise = n_noise;
}

Ref<Noise> ChunkManager::get_noise(){
    return map_noise;
}

void ChunkManager::generate_chunk(Vector2i id){
    if(map_noise.is_null() || chunk_count > max_chunk_count){return;}

    chunk_map.emplace(id , std::make_unique<Chunk>(base_chunk_size));
    chunk_map[id] -> init(id , map_noise);
    chunk_states[id].loaded = true;
    chunk_count++;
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

int ChunkManager::get_chunk_count(){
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

void ChunkManager::delete_chunk(Vector2i index){
    chunk_map.erase(index);
    chunk_count --;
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
    if(map_noise.is_valid()){
        is_loaded = true;
    }
}

/* void ChunkManager::generate_chunks(Vector3 size , Ref<Noise> noise , int count = 100){
    Time* time_obj = Time::get_singleton();
    UtilityFunctions::print("Start");
    UtilityFunctions::print(time_obj -> get_ticks_msec());
    int x = int(size.x);
    int y = int(size.y);
    int z = int(size.z);
    chunks.reserve(count);
    for(int count_x = 0;count_x < count ; count_x++){
        for(int count_y = 0;count_y < count ; count_y++){
            Ref<Chunk> chunk = memnew(Chunk(x , y , z));
            chunk -> init(Vector2i(count_x , count_y) , noise);
            chunks.push_back(chunk);
        }
    }
    emit_signal("loaded");
    UtilityFunctions::print("Finish!");
    UtilityFunctions::print(time_obj -> get_ticks_msec());
    is_loaded = true;
} */

void ChunkManager::_bind_methods(){
    ADD_SIGNAL(MethodInfo("loaded"));

    ClassDB::bind_method(D_METHOD("get_noise") , &ChunkManager::get_noise);
    ClassDB::bind_method(D_METHOD("set_noise" , "noise") , &ChunkManager::set_noise);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT ,"noise" , godot::PROPERTY_HINT_RESOURCE_TYPE , "Noise") , "set_noise" , "get_noise");
}