#include "EntityConfig.h"
#include "Components/EntityMovableComponent.h"
#include <algorithm>

using namespace minecraft;

EntityConfig make_player(){
    EntityConfig config{};
    config.type_id = "minecraft:player";
    config.components.emplace_back(EntityMovableComponent{});

    return std::move(config);
}