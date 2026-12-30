#pragma  once

#include "Level/Chunk/ChunkManager.h"
#include "Entities/EntityManager.h"
#include "DimensionInfo.h"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/string.hpp"
#include <cstdint>
#include <string>
 
namespace minecraft{
    class World;

    class Dimension : public godot::Node3D{
        GDCLASS(Dimension , godot::Node3D)

        protected:
            uint8_t id = 0;
            std::string strid = "";
            godot::Ref<DimensionInfo> info;
            bool is_default = false;

            ChunkManager* chunk_manager = nullptr;
            EntityManager* entity_manager = nullptr;
            World* world = nullptr;

        public:
            virtual ~Dimension();
            Dimension();
            Dimension(World* _world,godot::Ref<DimensionInfo> info , uint8_t p_id);

            void _ready() override;
            static void _bind_methods();
            World* get_world();
            std::string get_id();
            ChunkManager* get_chunk_manager();
            godot::Ref<DimensionInfo> get_dimension_info() const;
    };
    
}