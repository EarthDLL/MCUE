#pragma once

#include "godot_cpp/variant/vector3.hpp"
#include <memory>
#include <string>
#include <vector>
namespace minecraft{

    class BlockModelShapeBox{
        public:
            godot::Vector3 position = godot::Vector3();
            godot::Vector3 end = godot::Vector3();
            std::string texture_index[6] = {};
            std::string texture_index_fallback[6] = {};
    };

    class BlockModelShapePlate{
        public:
            godot::Vector3 position = godot::Vector3();
            godot::Vector3 end = godot::Vector3();
            std::string texture_index = "";
    };

    class BlockModel{
        public:
            std::string name = "";
            short min_texture_count = 1;
            short max_texture_count = 1;
            std::vector<std::shared_ptr<BlockModelShapeBox>> boxs;
            std::vector<std::shared_ptr<BlockModelShapePlate>> plates;

            void add_box(std::shared_ptr<BlockModelShapeBox> box);
            void add_plate(std::shared_ptr<BlockModelShapePlate> plate);
            BlockModel(std::string p_name , short p_min_count , short p_max_count);

    };

}