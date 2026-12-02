
#include "godot_cpp/classes/standard_material3d.hpp"

using namespace godot;

class MaterialGenerator {

protected:
    static Ref<godot::StandardMaterial3D> solid_block_material;

public:
    static Ref<godot::StandardMaterial3D> get_block_material();
};
