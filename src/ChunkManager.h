#pragma once

#include "Chunk.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/classes/time.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <memory>
#include <mutex>
#include <unordered_map>
#include <atomic>
#include "Tool.h"

struct ChunkState{
    bool loaded = false;
    int ticket_time = 0;
    std::atomic<uint32_t> locks = 0;
};

class ChunkManager : public godot::Node3D{
    GDCLASS(ChunkManager , godot::Node3D)

protected:
    //数据结构
    std::unordered_map<Vector2i , std::unique_ptr<Chunk>> chunk_map;
    std::unordered_map<Vector2i , ChunkState> chunk_states;
    int chunk_count = 0;
    int max_chunk_count = 1024;

    //维度的信息
    Vector3i base_chunk_size = Vector3i(16 , 256 , 16);
    int base_line_height = 0;
    Ref<Noise> map_noise;

    //引擎信息
    static Time* TIME;
    static Engine* ENGINE;
    
    void delete_chunk(Vector2i index);
    void generate_chunk(Vector2i id);
public:
    inline static bool is_loaded = false;

    ChunkManager();
    ~ChunkManager();

    //维度信息
    void set_base_line_height( int new_height);
    void set_base_chunk_size(Vector3i new_size);
    void set_noise(Ref<Noise> n_noise);
    Ref<Noise> get_noise();
    //引擎
    void _physics_process(double p_delta) override;
    void _ready() override;
    static void _bind_methods();
    //数据结构
    std::mutex map_lock;
    void ticket(Vector2i chunk_id ,int ttl);
    Chunk* get_pin_chunk_ptr(Vector2i index,short symbol);

    void unpin_chunk(Vector2i index,short symbol);
    bool is_chunk_pinned(Vector2i index);
    bool is_chunk_loaded(Vector2i index);
    int get_chunk_count();
    void check_chunks();
    
};