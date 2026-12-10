
#include "World.h"
#include "godot_cpp/classes/engine.hpp"


using namespace minecraft;

World::World(){
    auto ENGINE = godot::Engine::get_singleton();
    ENGINE->register_singleton("World" , this);
}

World::~World(){
    auto ENGINE = godot::Engine::get_singleton();
    ENGINE->unregister_singleton("World");
}

void World::_ready(){
    
}

void World::_bind_methods(){

}