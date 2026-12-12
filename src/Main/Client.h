#include "godot_cpp/classes/camera3d.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/variant/variant.hpp"

namespace minecraft{

using ClassDB = godot::ClassDB;
using Variant = godot::Variant;

class World;
class RenderManager;
class ChunkManager;
class CameraControl;

class Client : public godot::Node3D{
    GDCLASS(Client , godot::Node3D)

protected:
    World* world = nullptr;
    //客户端管理
    RenderManager* render_manager = nullptr;

    godot::Camera3D* camera;
    CameraControl* camera_control;

    

public:
    World* get_world();
    RenderManager* get_render_manager();
    godot::Camera3D* get_camera();
    bool set_camera(godot::Camera3D* new_camera);

    void _ready() override;
    void _physics_process(double _delta) override;
    void _process(double _delta) override;
    void start();
    Client();
    Client(World* _world);
    ~Client();
    static void _bind_methods();
};
}