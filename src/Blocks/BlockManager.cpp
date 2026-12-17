#include "BlockManager.h"

#include "Block.h"
#include "Blocks/Dirt.h"
#include "Blocks/Air.h"
#include "OakLog.h"
#include "Stone.h"
#include "godot_cpp/classes/engine.hpp"
#include <cstdint>
#include <memory>

namespace minecraft{

void BlockManager::_bind_methods(){
	
}

BlockManager::BlockManager(){
	//注册单例
    godot::Engine* engine = godot::Engine::get_singleton();
    if(engine != nullptr){
        engine -> register_singleton("BlockManager" , this);
    }

	singleton = this;
}
BlockManager::~BlockManager(){
	godot::Engine* engine = godot::Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("BlockManager" );
    }
}

BlockManager* BlockManager::get_singleton(){
	return singleton;
}

void BlockManager::initialize(){
	initialize_block_infos();
	initialize_block_mask();
}


block_vector* BlockManager::get_block_list(){
	return &blocks;
}

void BlockManager::initialize_block_infos(){

	uint16_t current_type_id = 0;
	
	add_block(std::make_shared<Air>());
	add_block(std::make_shared<Dirt>());
	add_block(std::make_shared<Stone>());
	add_block(std::make_shared<OakLog>());
    
	is_loaded = true;
	BPalette::manager = this;
}

void BlockManager::initialize_block_mask(){
	solid_mask.resize((BlockManager::block_state_count >> 6) + 1);
	for(auto& state : block_states){
		if(state.solid_type == Block::FULL){
            auto id = state.id;
            solid_mask[id>>6] |= (1ull << (id%64));
		}
	}
}

BlockType* BlockManager::get_block_type(string id){
	auto result = block_type_table.find(id);
	if(result != block_type_table.end()){
		return result ->second;
	}
	return nullptr;
}
BlockState* BlockManager::get_block_state(string id){
	BlockType* type = get_block_type(id);
	if(type != nullptr){return type -> default_state;}

	return nullptr;
}

BlockState* BlockManager::get_block_state(uint32_t id){
	if(id < block_state_count){
		return &block_states[id];
	}
	return nullptr;
}

void BlockManager::add_block(std::shared_ptr<Block> block){
	blocks.push_back(block);
	blocks.back()->set_num_id(block_type_count);
	block_types.emplace_back(BlockType{block , block_type_count});
	

	auto& block_type = block_types.back();
	block_type_table[block_type.idstr] = &block_type;
	if(block_type.state_count > 1){
		for(uint16_t index = 0;index < block_type.state_count;++index){
			auto multiplier = index;
			block_states.emplace_back();
			auto& state = block_states.back();
			state.id = block_state_count++;
			state.block_type = &block_type;
			state.solid_type = block_type.block -> get_solid_type();
			state.inner_id = index;
			state.values.reserve(block_type.property_ids.size());
			for(uint16_t pty_index = 0 ; pty_index < block_type.property_ids.size();++pty_index){
				state.values.emplace_back(multiplier / block_type.state_multipliers[pty_index]);
				multiplier %= block_type.state_multipliers[pty_index];
			}
			block_type.states.push_back(&state);
		}
		block_type.default_state = block_type.states[0];
	}else{
		block_type.state_count = 1;
		block_states.emplace_back();
		auto& state = block_states.back();
		state.id = block_state_count++;
		state.solid_type = block_type.block -> get_solid_type();
		state.block_type = &block_type;
		state.inner_id = 0;
		block_type.states.push_back(&state);
		block_type.default_state = &state;
	}
	

	block_type_count ++;
}

void BlockManager::_ready(){

}

}