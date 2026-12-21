#include "Level/Chunk/ChunkManager.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/wrapped.hpp"


namespace minecraft {
    class PhysicsManager : public godot::Node{
        GDCLASS(PhysicsManager , godot::Node)

        private:
            ChunkManager* chunk_manager = nullptr;

        public:
            static void _bind_methods();
            void tick();
    };
}