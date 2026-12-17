#pragma once

#include "Level/Chunk/ChunkSection.h"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>
#include <string>

using string = std::string;


namespace minecraft{
class BlockProperty;
class BlockType;
class Block;
class BlockState;
class BlockManager;
class BPaletteBIG;
class BPaletteGLOBAL;
class RenderManager;
class BlockPropertyWrapper;

using string_vector = std::vector<std::string>;
using property_vector = std::vector<std::shared_ptr<BlockProperty>>;

//------

class BlockFace{
	protected:
		string_vector texture_ids;
	public:
		static void _bind_methods();
		static BlockFace get_full_block_face(std::string north , std::string south , std::string west , std::string east , std::string up,std::string down);
		string_vector* get_texture_ids_ptr();
		BlockFace(string_vector ids);
};


struct BlockModelDescription{
	public:
		enum MODEL_RORATE_TYPE{
			MODEL_RORATE_NORMAL,
			MODEL_RORATE_DOWN,
			MODEL_RORATE_WEST,
			MODEL_RORATE_EAST,
			MODEL_RORATE_NORTH,
			MODEL_RORATE_SOUTH,
		};
		std::string model_name = "";
		MODEL_RORATE_TYPE rotation = MODEL_RORATE_NORMAL;
};

class Block{
	friend BlockType;
	public:
		enum SolidType{
			FULL,
			MODEL,
			ENTITY,
			AIR
		};
	protected:
		//基本信息
		string id = "";
		string localication_key = "";
		uint16_t num_id = 0;

		//数据
		property_vector propertys;

		//材质
		BlockFace block_face;
		string default_block_model = "";
		SolidType solid_type = FULL;
		
	public:
		void set_id(string new_id);
		string get_id();

		void set_num_id(uint16_t new_id);
		uint16_t get_num_id();

		void set_default_model_id(string new_model);
		string get_default_model();

		void set_solid_type(SolidType type);
		SolidType get_solid_type();

		void set_block_face(BlockFace n);
		BlockFace* get_block_face();

		void add_property(std::unique_ptr<BlockProperty>& property);

		Block();

		virtual BlockModelDescription get_model(BlockPropertyWrapper wrapper);
};

class BlockProperty{
	public:
		enum PropertyType{
			INT,
			BOOL,
			ENUM,
		};
		PropertyType type = INT;
		string name = "";
		uint16_t index = 0;
		virtual bool is_value_valid(int value);
		virtual uint16_t get_value_index(string value);
		virtual uint16_t get_value_index(uint16_t value);
		virtual uint16_t get_multiplier();
};

class IntBlockProperty : public BlockProperty {
	public:
		uint16_t min_value = 0;
		uint16_t max_value = 1;
		bool is_value_valid(int value) override;
		uint16_t get_value_index(uint16_t value) override;
		uint16_t get_multiplier() override;
};

class BoolBlockProperty : public BlockProperty {
	public:
		uint16_t get_value_index(uint16_t value) override;
		bool is_value_valid(int value) override;
		uint16_t get_multiplier() override;
};

class EnumBlockProperty : public BlockProperty {
	public:
		std::vector<string> possible_values;
		uint16_t length = 0;
		bool is_value_valid(int value) override;
		uint16_t get_value_index(string value) override;
		uint16_t get_multiplier() override;
};

class BlockState{
	friend BlockManager;
	friend BPaletteGLOBAL;
	friend BPaletteBIG;
	friend BPalette;
	friend BPaletteMIN;
	friend BPaletteSMALL;
	friend RenderManager;
	protected:
		uint32_t id = 0;
		uint16_t inner_id = 0;
		std::vector<uint64_t> values;
		BlockType* block_type;
	public:
		Block::SolidType solid_type = Block::FULL;

		BlockState* set_value(string name , bool value);//TODO
		BlockState* set_value(string name , int value);
		BlockState* set_value(string name , string value);
		uint64_t get_value(uint16_t index);
		BlockType* get_block_type();

		BlockState();
};

class BlockType{
	public:
		uint16_t id = 0;
		string idstr = "";
		BlockState* default_state = nullptr;
		std::shared_ptr<Block> block;
		std::vector<uint32_t> state_multipliers;
		std::vector<BlockState*> states;
		uint16_t state_count = 0;
		property_vector* property_container = nullptr;
		std::vector<string> property_ids;
		BlockType(std::shared_ptr<Block> block , uint16_t goal_id);

		std::shared_ptr<BlockProperty> get_property(std::string id);
	};

}