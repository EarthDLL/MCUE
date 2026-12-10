#include "Blocks/Block.h"
#include "Blocks/BlockManager.h"
#include "ChunkSection.h"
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
    each_length = 32;
}

void ChunkSection::set_block_state(BlockState* state , uint16_t index){
    uint32_t state_id = palette -> get_id(state);
    if(state_id == -1 ){
        upgrade();
        state_id = palette -> get_id(state);
    }
    
    set_block_state_directly(blocks , state_id , index);
}

void ChunkSection::set_block_state(BlockState* state , uint8_t x , uint8_t y , uint8_t z){
    set_block_state(state , get_index(x,y,z));
}

void ChunkSection::set_block_state_directly(std::vector<uint32_t>& vec ,  uint32_t state_id , uint16_t index){
    uint8_t offest = (index % each_32_count * (each_length));
    vec[index / each_32_count] &= ~(((uint64_t(1u) << each_length) -1) << offest);
    vec[index / each_32_count] |= (state_id << offest);
}

BlockState* ChunkSection::get_block_state(uint16_t index){
    uint32_t state_id = blocks[index / each_32_count] << each_length*(each_32_count - index % each_32_count - 1) >> each_length *(each_32_count-1);
    return palette->get_block_state(state_id);
}

BlockState* ChunkSection::get_block_state( uint8_t x , uint8_t y , uint8_t z ){
    return get_block_state(get_index(x,y,z));
}

uint16_t ChunkSection::get_index(uint8_t x , uint8_t y , uint8_t z){
    return x * (size.y * size.z) + z * size.y + y;
}

void ChunkSection::upgrade(){
    switch(level){
        case SECTION_LEVEL_MIN:
            {
            each_32_count = 8; // 16 - 4个二进制
            each_length = 4;

            std::vector<uint32_t> new_blocks; //数据迁移
            new_blocks.resize(block_count / each_32_count + 1);
            std::unique_ptr<BPaletteSMALL> new_palette = std::make_unique<BPaletteSMALL>(palette->get_block_state(0));

            uint32_t new_id = new_palette->get_id(palette->get_block_state(0));
            for(auto it = new_blocks.begin() ; it != new_blocks.end();){
                for(int i = 0 ; i< each_32_count ; i++){
                    *it &= ((new_id) << (each_length * i)) ;
                }
                ++it;
            }

            blocks.swap(new_blocks);
            palette = std::move(new_palette);

            level = SECTION_LEVEL_SMALL;
            }
            break;
        case SECTION_LEVEL_SMALL:
            {
            uint32_t new_32_count = 4;
            uint32_t new_each_length = 8;

            std::vector<uint32_t> new_blocks;
            new_blocks.resize(block_count / new_32_count + 1);
            std::unique_ptr<BPaletteBIG> new_palette = std::make_unique<BPaletteBIG>(palette->get_block_state(0));

            uint16_t new_size = new_blocks.size();
            for(uint16_t uint_index = 0;uint_index<new_size;++uint_index){
                for(int i = 0 ; i < new_32_count;++i){
                    new_blocks[uint_index] &= ((new_palette -> get_id(get_block_state(uint_index * each_32_count + i))) << (32 / each_32_count * i));
                }
            }

            each_32_count = new_32_count;
            each_length = new_each_length;
            blocks.swap(new_blocks);
            palette = std::move(new_palette);

            level = SECTION_LEVEL_BIG;
            }
            break;
        case SECTION_LEVEL_BIG:
            {
            uint32_t new_32_count = 1;
            uint32_t new_each_length = 32;

            std::vector<uint32_t> new_blocks;
            new_blocks.resize(block_count / new_32_count + 1);
            std::unique_ptr<BPaletteGLOBAL> new_palette = std::make_unique<BPaletteGLOBAL>(palette->get_block_state(0));

            uint16_t new_size = new_blocks.size();
            for(uint16_t uint_index = 0;uint_index<new_size;++uint_index){
                new_blocks[uint_index] = new_palette -> get_id(get_block_state(uint_index));
            }

            each_32_count = new_32_count;
            each_length = new_each_length;
            blocks.swap(new_blocks);
            palette = std::move(new_palette);

            level = SECTION_LEVEL_GLOBAL;
            }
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
