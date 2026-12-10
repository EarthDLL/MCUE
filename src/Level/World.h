#include "Tool/Tool.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "Entities/Player.h"
#include "Level/Dimension/Dimension.h"
#include <vector>

namespace minecraft{
    class World : public godot::Node{
        GDCLASS(World , godot::Node)

        private:
            std::vector<ObjRef<Player>> players;
            std::vector<Dimension> dimensions;

        public:
            void _ready() override;
            static void _bind_methods();
            World();
            ~World();
    };
}