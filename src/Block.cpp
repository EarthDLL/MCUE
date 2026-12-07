#include "Block.h"
#include <cstdint>

namespace minecraft{

// --- BlockFace ---

string_vector* BlockFace::get_texture_ids_ptr(){
	return &texture_ids;
}

BlockFace::BlockFace(string_vector ids) : texture_ids(ids){}

// --- Block ---

Block::Block() : block_face({}){
	
}

void Block::add_property(std::unique_ptr<BlockProperty>& property){
	propertys.emplace_back(std::move(property));
}

void Block::set_id(string new_id){
	id = new_id;
}

string Block::get_id(){
	return id;
}

void Block::set_num_id(uint16_t new_id){
	num_id = new_id;
}

uint16_t Block::get_num_id(){
	return num_id;
}

void Block::set_block_face(BlockFace n){
	block_face = n;
}

BlockFace* Block::get_block_face(){
	return &block_face;
}

void Block::set_solid_type(SolidType n){
	solid_type = n;
}
Block::SolidType Block::get_solid_type(){
	return solid_type;
}

void Block::set_model_id(string new_model){
	block_model = new_model;
}
string Block::get_model(){
	return block_model;
}



// --- BlockProperty ---

bool BlockProperty::is_value_valid(int value){
	return false;
}

uint16_t BlockProperty::get_value_index(string value){
	return 0;
}
uint16_t BlockProperty::get_value_index(uint16_t value){
	return 0;
}

bool BoolBlockProperty::is_value_valid(int value){
	return true;
}

uint16_t BoolBlockProperty::get_value_index(uint16_t value){
	return value > 0 ? 1 : 0;
}
uint16_t BoolBlockProperty::get_multiplier(){
	return 2;
}

bool IntBlockProperty::is_value_valid(int value){
	return (value >= min_value && value <= max_value);
}

uint16_t IntBlockProperty::get_value_index(uint16_t value){
	return value - min_value;
}

uint16_t IntBlockProperty::get_multiplier(){
	return max_value - min_value + 1;
}

uint16_t EnumBlockProperty::get_value_index(string value){
	for(int i=0;i<length;i++){
		if(value == possible_values[i])return i;
	}
	return 0;
}

bool EnumBlockProperty::is_value_valid(int value){
	return value < length;
}

uint16_t EnumBlockProperty::get_multiplier(){
	return length;
}

// --- BlockType ---

BlockType::BlockType(std::shared_ptr<Block> block , uint16_t goal_id) : id(goal_id){
	idstr = block -> get_id();
	property_container = &(block -> propertys);
	this -> block = block;

	uint16_t multiplier = 1;

	if(property_container->size() > 0){
		//处理属性
		property_ids.reserve(property_container -> size());
		for(auto& property : *property_container){
			property_ids.push_back(property -> name);
		}

		
		state_multipliers.resize(property_container -> size());
		for(uint16_t index = property_container -> size() -1; index >= 0;--index){
			state_multipliers[index] = multiplier;
			index *= (*property_container)[index] -> get_multiplier();
		}
	}
	state_count = multiplier;
}

// --- BlockState ---
BlockType* BlockState::get_block_type(){
	return block_type;
}

BlockState::BlockState(){
	
}
}

