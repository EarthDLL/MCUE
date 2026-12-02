
#include "ChunkManager.h"
#include "godot_cpp/classes/base_material3d.hpp"
#include "godot_cpp/classes/mesh_instance3d.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector4.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class RenderManager;


using RMD = RenderManager;

class ChunkRenderInfo {
public:
    Vector4i is_edge_rendered = Vector4i();
    bool is_center_rendered = false;
    MeshInstance3D* instance;
};

class RenderManager : public godot::Node3D {
    GDCLASS(RenderManager , godot::Node3D)

protected:
    static const short LOCK_SYMBOL = 1;
    std::unordered_map<Vector2i , ChunkRenderInfo> render_infos;

    Ref<BaseMaterial3D> material = nullptr;
    std::vector<PackedVector2Array>* uv_list;
    std::unordered_map<std::string , int>* uv_table;
    std::vector<int> block_uvs;
    std::vector<int> block_start_uv;
    ObjRef<Node3D> player;
    std::vector<Chunk*> render_pool;

    Ref<Thread> render_thread;

    static Time* TIME;
    static Engine* ENGINE;
    static ChunkManager* CM;

    short view_range = 8;

public:
    inline static bool is_resources_loaded = false;
    inline static bool is_loaded = false;

    static void _bind_methods();
    void _ready() override;
    void _physics_process(double _delta) override;
    void render();
    void render_chunk(Chunk* chunk);
    ~RenderManager();
    RenderManager();

    void set_material(Ref<BaseMaterial3D> new_material);
    Ref<BaseMaterial3D> get_material();
    void set_player(Node3D* p);
    void set_uv_list(std::vector<PackedVector2Array>* n);
    void set_uv_table( std::unordered_map<std::string , int>* n);
    void initialize();
};

