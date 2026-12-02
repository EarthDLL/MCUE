#include "Block.h"
#include "BlockManager.h"
#include "ChunkSection.h"
#include <algorithm>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>


namespace minecraft{


ChunkSection::ChunkSection(){
    //默认构建MIN
    blocks.resize(1);
    palette = std::make_unique<BPaletteMIN>(BPalette::manager -> get_block_state(0));
    block_count = size.x *size.y *size.z;
    each_32_count = 4097; // 无论什么情况都返回0
}

void ChunkSection::set_block_state(BlockState* state , uint8_t x , uint8_t y , uint8_t z){
    uint32_t state_id = palette -> get_id(state);
    if(state_id == -1 ){
        upgrade();
        state_id = palette -> get_id(state);
    }
    uint32_t index = y * (size.x * size.z) + x * size.z + size.z;
    
    set_block_state_directly(blocks , state_id , index);
    
}

void ChunkSection::set_block_state_directly(std::vector<uint32_t>& vec ,  uint32_t state_id , uint16_t index){
    vec[index / each_32_count] = (state_id << (index % each_32_count * (32 / each_32_count)));
}

void ChunkSection::upgrade(){
    switch(level){
        case SECTION_LEVEL_MIN:
            {
            each_32_count = 8; // 16 - 4个二进制

            std::vector<uint32_t> new_blocks; //数据迁移
            new_blocks.resize(block_count / each_32_count + 1);
            std::unique_ptr<BPaletteSMALL> new_palette = std::make_unique<BPaletteSMALL>(palette->get_block_state(0));

            uint32_t new_id = new_palette->get_id(palette->get_block_state(0));
            for(auto it = new_blocks.begin() ; it != new_blocks.end();){
                for(int i = 0 ; i< each_32_count ; i++){
                    *it &= ((new_id) << each_32_count * 4) ;
                }
                ++it;
            }

            blocks.swap(new_blocks);
            palette = std::move(new_palette);

            level = SECTION_LEVEL_SMALL;
            }
            break;
        case SECTION_LEVEL_SMALL:
            break;
        case SECTION_LEVEL_BIG:
            break;
        default:break;
    }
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
