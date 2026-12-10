#include "Tool/Tool.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "Entities/Player.h"
#include "Level/Dimension/Dimension.h"
#include <vector>

namespace minecraft{
    class World : public godot::Node{
        GDCLASS(World , godot::Node)

        protected:
            std::vector<ObjRef<Player>> players;
            std::vector<Dimension*> dimensions;

            godot::Ref<godot::Thread> load_thread;

        public:
            void _ready() override;
            void load();
            void _enter_tree() override;
            static void _bind_methods();
            World();
            ~World();
    };
}