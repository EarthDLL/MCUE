#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/wrapped.hpp"


namespace minecraft::GUI{
    class GUIInit : public godot::Control{
        GDCLASS(GUIInit , godot::Control)

        godot::Ref<godot::Thread> thread;
    public:
        static void _bind_methods();
        void _ready() override;
        void _physics_process(double _delta) override;
        void finish_anima();
        void jump();
        void load();

    };
}