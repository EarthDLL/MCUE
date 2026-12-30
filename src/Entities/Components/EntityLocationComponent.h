#include "EntityComponent.h"
#include "godot_cpp/variant/vector3.hpp"
#include <cstdint>
using namespace minecraft;

struct EntityLocationComponent : public EntityComponent{
    using Vector3 = godot::Vector3;
    public:
        Vector3 position = Vector3();
        uint8_t dimension = 0;
};