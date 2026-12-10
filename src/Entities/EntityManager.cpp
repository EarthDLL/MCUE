#include "EntityManager.h"

using namespace minecraft;

void EntityManager::_bind_methods(){

}

EntityManager::EntityManager(){

}
EntityManager::EntityManager(Dimension* di) : dimension(di){

}
EntityManager::~EntityManager(){

}

void EntityManager::set_dimension(Dimension* di){
    dimension = di;
}