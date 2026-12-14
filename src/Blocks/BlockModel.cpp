#include "BlockModel.h"
#include "Tool/Tool.h"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include <utility>

using namespace minecraft;

BlockModel::BlockModel(std::string p_name , short p_min_count , short p_max_count)
    :name(p_name) , min_texture_count(p_min_count) , max_texture_count(p_max_count){
        if(name == ""){WARN("BlockModel with no name will not unvalid!")}
}

void BlockModel::add_box(std::shared_ptr<BlockModelShapeBox> box){
    boxs.push_back(box);
}
void BlockModel::add_plate(std::shared_ptr<BlockModelShapePlate> plate){
    plates.push_back(plate);
}