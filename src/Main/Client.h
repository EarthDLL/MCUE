#include "Level/Chunk/ChunkManager.h"
#include "Render/RenderManager.h"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/variant/variant.hpp"

namespace minecraft{

using ClassDB = godot::ClassDB;
using Variant = godot::Variant;

class Client : public godot::Node3D{
    GDCLASS(Client , godot::Node3D)

protected:
    ChunkManager* chunk_manager = nullptr;
    RenderManager* render_manager = nullptr;
    godot::Ref<Noise> noise = nullptr;
    Node3D* player = nullptr;

    void set_player(Node3D* p);
    Node3D* get_player();
    void set_noise(godot::Ref<Noise> new_noise);
    godot::Ref<Noise> get_noise();
    void set_render_manager(RenderManager* m);
    RenderManager* get_render_manager();
    void set_chunk_manager(ChunkManager* m);
    ChunkManager* get_chunk_manager();
    

public:
    void _ready() override;
    void start();
    Client();
    ~Client();
    static void _bind_methods();
};
}