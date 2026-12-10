#pragma once

#include "godot_cpp/classes/node.hpp"

#include <cstdint>
#include <memory>
#include <vector>
#include <unordered_map>

#include "Block.h"
#include "Level/Chunk/ChunkSection.h"


namespace minecraft{
    class BlockManager;

    class BlockManager : public godot::Node {
        friend BlockState;
        GDCLASS(BlockManager , Node);
    protected:
        inline static BlockManager* singleton;
    public:
        inline static std::vector<BlockState> block_states;
        inline static std::vector<BlockType> block_types;
        inline static std::vector<std::shared_ptr<Block>> blocks;

        inline static std::unordered_map<string , BlockType*> block_type_table;
        
        inline static bool is_loaded = false;
        inline static uint16_t block_type_count = 0;
        inline static uint32_t block_state_count = 0;

        void initialize_block_infos();
        void _ready() override;
        static void _bind_methods();
        static BlockState* get_block_state(uint32_t id);
        void add_block(std::shared_ptr<Block> block);
        static BlockManager* get_singleton();

        BlockManager();
        ~BlockManager();
    };
}

