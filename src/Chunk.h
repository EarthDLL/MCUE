#pragma once

#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <cstdint>
#include <vector>

using namespace godot;



class Chunk  {

protected:
	std::vector<unsigned short> blocks;
	std::vector<uint64_t> solid_mask;

public:
	Chunk(unsigned short x , unsigned short y , unsigned short z);
	Chunk(Vector3i size);
	~Chunk();
	Vector2i index = Vector2i();
	Vector3i size = Vector3(16,256,16);

	void init(Vector2i new_index , Ref<Noise> noise);
	int get_block_index(unsigned short x , unsigned short y , unsigned short z);
	int get_mask_index(unsigned short x , unsigned short y , unsigned short z);
	int get_block_counts();
	unsigned short get_block_id(unsigned short x , unsigned short y ,unsigned short z);
	void set_block_id(unsigned short x , unsigned short y ,unsigned short z , unsigned short id);
	std::vector<uint64_t>* get_solid_mask_ptr();
};
