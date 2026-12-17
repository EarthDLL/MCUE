#pragma once

#include "Blocks/Block.h"
#include "godot_cpp/classes/noise.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <cstdint>
#include <vector>
#include "ChunkSection.h"

namespace minecraft{
class RenderManager;

using Vector2i = godot::Vector2i;
using Vector3i = godot::Vector3i;


class Chunk  {
	friend RenderManager;
	protected:
		std::vector<ChunkSection> sections;
		uint16_t height = 256;
		
	public:
		Vector2i chunk_index = Vector2i();
		uint8_t section_count = 16;
		
		Chunk(uint16_t new_height = 256);
		~Chunk();

		void init(Vector2i new_index , godot::Ref<godot::Noise> noise);

		ChunkSection& get_section(uint8_t index);
		BlockState* get_block_state(uint8_t x , uint16_t y , uint8_t z);
		void set_block_state(uint8_t x , uint16_t y , uint8_t z , BlockState* state);

		uint32_t get_block_counts();
};
}

