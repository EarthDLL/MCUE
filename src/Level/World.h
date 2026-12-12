#pragma once

#include "Dimension/Dimension.h"
#include "Dimension/DimensionInfo.h"
#include "Tool/Tool.h"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "Entities/Player.h"
#include "Level/Dimension/Dimension.h"
#include <memory>
#include <vector>

namespace minecraft{

    class World : public godot::Node{
        GDCLASS(World , godot::Node)

        protected:
            std::vector<std::shared_ptr<Player>> players;
            std::vector<Dimension*> dimensions;

            godot::Ref<godot::Thread> load_thread;
            
            Dimension* default_dimension = nullptr;
            std::shared_ptr<Player> client_player = nullptr;

            void register_dimension(godot::Ref<DimensionInfo> info);

        public:
            void _ready() override;
            void load();
            void _enter_tree() override;
            static void _bind_methods();
            World();
            ~World();

            Dimension* get_default_dimension();
            void set_default_dimension(Dimension* di);
            Dimension* get_dimension(std::string id);
    };
}