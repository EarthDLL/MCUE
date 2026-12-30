#pragma once

#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include <cstdint>
#include <vector>

namespace minecraft {
    class Dimension;
    class Entity;
    class EntityConfig;

    class EntityManager : public godot::Node3D{
        GDCLASS(EntityManager , godot::Node3D)

        protected:
            Dimension* dimension;
            std::vector<EntityConfig> entity_types;
            std::vector<Entity> entities;
            std::vector<uint32_t> entity_ids;

        public:
            void set_dimension(Dimension* di);
            static void _bind_methods();

            EntityManager();
            EntityManager(Dimension* di);
            ~EntityManager();

            void initialize();
    };
}
