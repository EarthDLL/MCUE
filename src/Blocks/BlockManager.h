#pragma once

#include "Block.h"
#include "Level/Chunk/ChunkSection.h"
#include "godot_cpp/classes/node.hpp"

#include <cstdint>
#include <deque>
#include <memory>
#include <vector>
#include <unordered_map>



namespace minecraft{
    class BlockManager;
    class BlockType;
    class Block;
    class BPalette;
    class RenderManager;

    using string = std::string;
    using block_vector = std::vector<std::shared_ptr<Block>>;

    class BlockManager : public godot::Node {
        friend BlockState;
        friend BPalette;
        friend RenderManager;
        GDCLASS(BlockManager , Node);
    protected:
        inline static BlockManager* singleton;
    public:
        inline static std::deque<BlockState> block_states;
        inline static std::deque<BlockType> block_types;
        inline static block_vector blocks;

        inline static std::unordered_map<string , BlockType*> block_type_table;
        inline static std::vector<uint64_t> solid_mask;

        
        inline static bool is_loaded = false;
        inline static uint16_t block_type_count = 0;
        inline static uint32_t block_state_count = 0;

        void initialize();
        void initialize_block_infos();
        void initialize_block_mask();
        void _ready() override;
        static void _bind_methods();
        static BlockState* get_block_state(uint32_t id);
        static BlockType* get_block_type(string id);
        static BlockState* get_block_state(string id);
        void add_block(std::shared_ptr<Block> block);
        static BlockManager* get_singleton();
        static block_vector* get_block_list();

        BlockManager();
        ~BlockManager();
    };

    
}

