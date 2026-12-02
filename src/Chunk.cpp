#include "Chunk.h"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <algorithm>
#include <cstdint>
#include <vector>
#include <cmath>

void Chunk::set_block_id(unsigned short x , unsigned short y ,unsigned short z , unsigned short id){
	int index = get_block_index(x,y,z);
	blocks[index] = 1;
	index += 1;
	if(id == 0){solid_mask[index >> 6] &= ~(1ULL << (index & 63));}
	else{solid_mask[index >> 6] |= 1ULL << (index & 63);}
}

Chunk::Chunk(Vector3i size) : Chunk(size.x , size.y , size.z){
}

Chunk::Chunk(unsigned short x , unsigned short y , unsigned short z){
	x = std::max( x , (unsigned short)(1));
	y = std::max( y , (unsigned short)(1));
	z = std::max( z , (unsigned short)(1));
	size = Vector3i(x,y,z);

	blocks = std::vector<unsigned short>(x * y * z);

	int solid_mask_size = ceil( x * y * z / 64.0) + 1;
	solid_mask.assign(solid_mask_size,0);
	solid_mask[0] = 1;
}

Chunk::~Chunk(){
	
}

void Chunk::init(Vector2i new_index , Ref<Noise> noise){
	index = new_index;
	for(int z = 0 ; z < size.z ; z ++){
		for(int x = 0 ; x < size.x ; x ++){
			int height = 64 + noise -> get_noise_2d(index.x * size.x + x, index.y * size.z + z) * 20;
			for(int y = 0 ; y < height ; y ++){
				set_block_id(x,y,z,1);
			}
		}
	}
}

int Chunk::get_block_index(unsigned short x , unsigned short y , unsigned short z){
	if(y < 0 || y >= size.y){return 0;}
	return y * size.x * size.z + z * size.x + x;
}

int Chunk::get_mask_index(unsigned short x , unsigned short y , unsigned short z){
	if(y < 0 || y >= size.y){return 0;}
	return y * size.x * size.z + z * size.x + x;
}

unsigned short Chunk::get_block_id(unsigned short x , unsigned short y ,unsigned short z){
   	return blocks[get_block_index(x,y,z)];
}

std::vector<uint64_t>* Chunk::get_solid_mask_ptr(){
	return &solid_mask;
}

int Chunk::get_block_counts(){
	return blocks.size();
}
