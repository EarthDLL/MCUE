#pragma once

#include "Chunk.h"
#include "ChunkSection.h"
#include "Tool/Tool.h"
#include "Level/Dimension/DimensionInfo.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/classes/time.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <atomic>

namespace minecraft {

using Noise = godot::Noise;
using Time = godot::Time;
using Engine = godot::Engine;

class ChunkManager : public godot::Node3D{
    GDCLASS(ChunkManager , godot::Node3D)
public:
    struct ChunkState{
        bool loaded = false;
        int ticket_time = 0;
        std::atomic<uint32_t> locks = 0;
    };

protected:
    //数据结构
    std::unordered_map<Vector2i , std::unique_ptr<Chunk>> chunk_map;
    std::unordered_map<Vector2i , ChunkState> chunk_states;
    int chunk_count = 0;
    int max_chunk_count = 1024;

    //维度的信息
    uint16_t chunk_height = 256;
    int base_line_height = 0;
    godot::Ref<Noise> map_noise;

    //引擎信息
    static Time* TIME;
    static Engine* ENGINE;
    
    void delete_chunk(Vector2i index);
    void generate_chunk(Vector2i id);
public:
    inline static bool is_loaded = false;
    ChunkSection empty_section;

    ChunkManager();
    ChunkManager(godot::Ref<DimensionInfo> info);
    ~ChunkManager();

    //维度信息
    void set_base_line_height(int new_height);
    void set_chunk_height(uint16_t new_height);
    godot::Ref<Noise> get_noise();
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
    uint16_t get_chunk_count();
    void check_chunks();
    ChunkSection* get_empty_section();
    
};

}