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
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/array.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/packed_vector3_array.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector4.hpp"
#include "godot_cpp/variant/vector4i.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>


namespace minecraft{

class RenderManager;
class Client;

using RMD = RenderManager;
using Vector4i = godot::Vector4i;
using MeshInstance3D = godot::MeshInstance3D;
using BaseMaterial3D = godot::BaseMaterial3D;
using PackedVector2Array = godot::PackedVector2Array;
using Thread = godot::Thread;
using Vector3 = godot::Vector3;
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
    std::vector<PackedVector2Array>* uv_list;
    std::unordered_map<std::string , int>* uv_table;

    //世界
    Client* client = nullptr;

    //本地数据
    inline static std::vector<int> block_uvs;
    inline static std::vector<int> block_start_uv;

    Camera3D* camera = nullptr;
    std::vector<Chunk*> render_pool;

    godot::Ref<Thread> render_thread;

    Time* TIME = nullptr;
    Engine* ENGINE = nullptr;
    ChunkManager* CM = nullptr;

    short view_range = 8;

    //临时数据
    Vector2i render_from = Vector2i();
    Vector2i render_to = Vector2i();
public:
    //所有RenderManager共用一套数据即可
    static inline bool is_loaded = false;

    static void _bind_methods();
    void _ready() override;
    void _physics_process(double _delta) override;
    void launch_render();
    void render_chunk(Chunk* chunk , ChunkRenderInfo& info );
    void render_section(ChunkRenderInfo& info , SectionConatiner* container , int index);
    void init_by_dimension(godot::Ref<DimensionInfo> dimension_info);
    ~RenderManager();
    RenderManager();

    void set_material(godot::Ref<BaseMaterial3D> new_material);
    godot::Ref<BaseMaterial3D> get_material();
    void set_uv_list(std::vector<PackedVector2Array>* n);
    void set_uv_table( std::unordered_map<std::string , int>* n);
    void set_client(Client* p_client);
    Client* get_client();
    void set_camera(godot::Camera3D* p_camera);
    void initialize();
};

}