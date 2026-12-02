
#include "godot_cpp/classes/image.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/standard_material3d.hpp"
#include "MaterialGenerator.h"
#include "godot_cpp/core/memory.hpp"

using namespace godot;

Ref<godot::StandardMaterial3D> MaterialGenerator::solid_block_material = nullptr;

Ref<StandardMaterial3D> MaterialGenerator :: get_block_material(){
    if(solid_block_material.is_valid()){
        return solid_block_material;
    }

    Ref<Image> texture = memnew(Image);
    
}