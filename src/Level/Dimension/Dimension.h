
#include "Level/Chunk/ChunkManager.h"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include <string>
 
namespace minecraft{
    class Dimension : public godot::Node3D{
        GDCLASS(Dimension , godot::Node3D)

        protected:
            std::string id = "";
            std::string noise_id = "";
            bool is_default = false;

            ChunkManager* chunk_manager;


        public:
            ~Dimension();
            Dimension();
            Dimension(std::string new_id , std::string noise_id , bool defaulted = false);

            void _ready() override;
            static void _bind_methods();
    };
}