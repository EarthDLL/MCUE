#include "Dimension.h"
#include "Level/Chunk/ChunkManager.h"
#include "Tool/Tool.h"

using namespace minecraft;

Dimension::Dimension(std::string new_id , std::string new_noise_id , bool defaulted)
    :id(new_id) , noise_id(new_noise_id) , is_default(defaulted){

}

Dimension::Dimension(){
    WARN("Dimension Should not be construct directly!")
}
Dimension::~Dimension(){
    
}

void Dimension::_ready(){
    chunk_manager = memnew(ChunkManager(noise_id));
    call_deferred("add_child" , chunk_manager);
}

void Dimension::_bind_methods(){

}