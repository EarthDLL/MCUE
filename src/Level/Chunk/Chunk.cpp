#include "Chunk.h"
#include "Blocks/BlockManager.h"//TODO init挪走
#include "godot_cpp/variant/vector2i.hpp"
#include <cstdint>
#include <vector>

namespace minecraft{

Chunk::Chunk(uint16_t new_height){
	new_height -= new_height % 16;
	height = new_height;

	section_count = height / 16;
	sections.reserve(section_count);
	for(uint8_t i=0;i<section_count;i++){
		sections.emplace_back();
	}
}

Chunk::~Chunk(){

}

ChunkSection& Chunk::get_section(uint8_t index){
	return sections[index];
}

void Chunk::init(Vector2i new_index , godot::Ref<godot::Noise> noise){
	chunk_index = new_index;
	for(int x = 0 ; x < 16 ; x ++){
		for(int z = 0 ; z < 16 ; z ++){
			int height = 64 + noise -> get_noise_2d(chunk_index.x * 16 + x, chunk_index.y * 16 + z) * 20;
			for(int y = 0 ; y < height-1 ; y ++){
				auto st = BlockManager::get_block_state("minecraft:dirt");
				set_block_state(x,y,z,BlockManager::get_block_state("minecraft:dirt"));
			}
			set_block_state(x,0,z,BlockManager::get_block_state("minecraft:stone"));
			set_block_state(x,height,z,BlockManager::get_block_state("minecraft:oak_log"));
		}
	}
}

uint32_t Chunk::get_block_counts(){
	return 16 * 16 * 16 * section_count;
}

BlockState* Chunk::get_block_state(uint8_t x , uint16_t y , uint8_t z){
	if(y / 16 >= section_count){return nullptr;}
	return sections[y/16].get_block_state(x , y%16 , z);
}

void Chunk::set_block_state(uint8_t x , uint16_t y , uint8_t z , BlockState* state){
	if(state == nullptr || y / 16 >= section_count){return;}
	sections[y/16].set_block_state(state, x, y%16 ,z);
}
}