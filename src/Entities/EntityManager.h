#pragma once

#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"

namespace minecraft {
    class Dimension;

    class EntityManager : public godot::Node3D{
        GDCLASS(EntityManager , godot::Node3D)

        protected:
            Dimension* dimension;
        public:
            void set_dimension(Dimension* di);
            static void _bind_methods();

            EntityManager();
            EntityManager(Dimension* di);
            ~EntityManager();
    };
}
