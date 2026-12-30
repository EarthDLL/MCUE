#include "EntityManager.h"
#include "Entity.h"
#include "Level/Dimension/Dimension.h"
#include "Entities/EntityConfig.h"
#include "Entities/Components/EntityComponent.h"
#include "Tool/Tool.h"

using namespace minecraft;

void EntityManager::_bind_methods(){

}

EntityManager::EntityManager(){
    WARN("EntityManager Should not be construct directly!")
}
EntityManager::EntityManager(Dimension* di) : dimension(di){
    entities.resize(2000);
    entity_ids.resize(2000,0);
}
EntityManager::~EntityManager(){

}

void EntityManager::set_dimension(Dimension* di){
    dimension = di;
}

void EntityManager::initialize(){

}