#pragma once

#include "Level/Chunk/Chunk.h"
#include "Level/Chunk/ChunkManager.h"
#include "Level/Dimension/DimensionInfo.h"
#include "Render/SectionContainer.h"
#include "godot_cpp/classes/base_material3d.hpp"
#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/mesh.hpp"
#include "godot_cpp/classes/mesh_instance3d.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/worker_thread_pool.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/array.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/packed_vector3_array.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector4.hpp"
#include "godot_cpp/variant/vector4i.hpp"
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>


namespace minecraft{

class RenderManager;
class Client;
struct BlockModelData;
class BlockModel;

using RMD = RenderManager;
using Vector4i = godot::Vector4i;
using MeshInstance3D = godot::MeshInstance3D;
using BaseMaterial3D = godot::BaseMaterial3D;
using PackedVector2Array = godot::PackedVector2Array;
using Thread = godot::Thread;
using Vector3 = godot::Vector3;
using Vector2 = godot::Vector2;
using UtilityFunctions = godot::UtilityFunctions;
using PackedVector3Array = godot::PackedVector3Array;
using Array = godot::Array;
using Mesh = godot::Mesh;
using ArrayMesh = godot::ArrayMesh;
using Camera3D = godot::Camera3D;


class RenderManager : public godot::Node3D {
    GDCLASS(RenderManager , godot::Node3D)

    class ChunkRenderInfo {
    public:
        uint8_t is_edge_rendered = 0;
        bool is_center_rendered = false;
        MeshInstance3D* instance;
        std::vector<godot::Array> mesh_data;
    };

protected:
    static const short LOCK_SYMBOL = 1;
    std::unordered_map<Vector2i , ChunkRenderInfo> render_infos;

    //从ResManager获取的指针
    godot::Ref<BaseMaterial3D> material = nullptr;
    std::vector<PackedVector2Array>* solid_uv_list;
    std::unordered_map<std::string , uint32_t>* solid_uv_table;

    //世界数据
    Client* client = nullptr;

    //本地数据
    inline static std::vector<std::vector<Vector3>> model_vertex_list;
    inline static std::unordered_map<std::string,uint32_t> model_vertex_table;
    inline static std::vector<BlockModelData> model_data;


    Camera3D* camera = nullptr;
    std::vector<Chunk*> render_pool;

    godot::Ref<Thread> render_thread;

    Time* TIME = nullptr;
    uint64_t start_time = 0;
    Engine* ENGINE = nullptr;
    ChunkManager* CM = nullptr;
    godot::WorkerThreadPool* worker = nullptr;

    short view_range = 8;

    //临时数据
    Vector2i render_from = Vector2i();
    Vector2i render_to = Vector2i();
    int render_work_id = -1;

    //状态
    std::atomic<bool> is_rendering = false;
public:
    static inline bool is_loaded = false;
    static void _bind_methods();
    
    void _ready() override;
    void _physics_process(double _delta) override;
    void launch_render();
    void render_chunk(int chunk_index_in_pool);
    void render_section(ChunkRenderInfo& info , uint32_t id_grid[][18][18] ,Vector3i index);
    void init_by_dimension(godot::Ref<DimensionInfo> dimension_info);
    ~RenderManager();
    RenderManager();

    godot::Ref<BaseMaterial3D> get_material();
    void set_client(Client* p_client);
    Client* get_client();
    void set_camera(godot::Camera3D* p_camera);
    void initialize();
    void initialize_block_models();
    void initialize_block_data();
    void register_block_model(BlockModel* model);
};

    struct BlockModelData{
        public:
            uint32_t vertex_list_index = 0;
            std::vector<uint32_t> uv_list;
            BlockModelData(uint32_t p_list_index , std::vector<uint32_t> p_uv_list);
    };
}