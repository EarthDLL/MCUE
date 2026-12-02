#include "Block.h"
#include "BlockManager.h"
#include "ChunkSection.h"
#include <cstdint>
#include <memory>


namespace minecraft{


ChunkSection::ChunkSection(){
    blocks.resize(1);
    palette = std::unique_ptr<BPaletteMIN>();
    block_count = size.x *size.y *size.z;
}

void ChunkSection::set_block_state(BlockState* state , uint8_t x , uint8_t y , uint8_t z){
    uint32_t state_id = palette -> get_id(state);
    if(state_id == -1 ){
        upgrade();
        state_id = palette -> get_id(state);
    }
    uint32_t index = y * (size.x * size.z) + x * size.z + size.z;
    
    blocks[index / each_32_count] = (state_id << (index % each_32_count * (32 / each_32_count)));

}

BlockState* BPalette::get_block_state(uint32_t id){
    return nullptr;
}
uint32_t BPalette::get_id(BlockState* state){
    return -1;
}
BPalette::BPalette(){}

BPaletteMIN::BPaletteMIN(BlockState* default_state){
    state = default_state;
}
BlockState* BPaletteMIN::get_block_state(uint32_t id){
    return state;
}
uint32_t BPaletteMIN::get_id(BlockState* state){
    return (this -> state == state) ? 0 : -1;
}

BPaletteSMALL::BPaletteSMALL(BlockState* default_state){
    states[0] = default_state;
    used_count = 1;
}
BlockState* BPaletteSMALL::get_block_state(uint32_t id){
    if(uint8_t(id) < 16){
        return states[uint8_t(id)];
    }
    return nullptr;
}
uint32_t BPaletteSMALL::get_id(BlockState* state){
    for(uint8_t i = 0; i<16;i++){
        if(state == states[i])return i;
    }
    if(used_count < 16){
        states[used_count] = state;
        return used_count ++;
    }
    return -1;
}

BPaletteBIG::BPaletteBIG(BlockState* default_state){
    states[0] = default_state;
    used_count = 1;
}
BlockState* BPaletteBIG::get_block_state(uint32_t id){
    return states[uint8_t(id)];
}
uint32_t BPaletteBIG::get_id(BlockState* state){
    uint16_t index = ((state -> id) & 31) * 16;
    while(true){
        if(states[index] == state){return index;}
        else if(states[index] == nullptr){
            if(used_count == 256){return false;}
            else{
                states[index] = state;
                return used_count++;
            }
        }
        index = (index + 1)%256;
    }
    return -1;
}


BPaletteGLOBAL::BPaletteGLOBAL(BlockState* default_state){
    default_value = default_state;
}
BlockState* BPaletteGLOBAL::get_block_state(uint32_t id){
    return this -> manager -> get_block_state(id);
}
uint32_t BPaletteGLOBAL::get_id(BlockState* state){
    return state -> id;
}

}
