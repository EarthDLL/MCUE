#pragma once

#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <cstdint>
#include <memory>
#include <vector>

namespace minecraft {
    class BlockState;
    using blockstate_vector = std::vector<BlockState*>;
    class BlockManager;
    class BPalette;
    

    enum SectionLevel {
        SECTION_LEVEL_MIN = 0,
        SECTION_LEVEL_SMALL = 1,
        SECTION_LEVEL_BIG = 2,
        SECTION_LEVEL_GLOBAL = 3,
    };

    class ChunkSection{
    protected:
        std::vector<uint32_t> blocks;
        SectionLevel level = SECTION_LEVEL_MIN;
        uint32_t block_count = 0;
        uint32_t each_32_count = 1;
        uint32_t each_length = 32;
        std::unique_ptr<BPalette> palette;

        void upgrade();
        
    public:
        uint16_t get_index(uint8_t x , uint8_t y , uint8_t z);
        BlockState* get_block_state(uint16_t index);
        BlockState* get_block_state( uint8_t x , uint8_t y , uint8_t z );
        uint32_t get_block_state_id( uint8_t x , uint8_t y , uint8_t z );
        uint32_t get_block_state_id( uint16_t index);
        uint32_t get_block_inner_id(uint16_t index);
        bool is_solid( uint8_t x , uint8_t y , uint8_t z );
        void set_block_state(BlockState* state , uint8_t x , uint8_t y , uint8_t z);
        void set_block_state(BlockState* state , uint16_t index);
        void set_block_state_directly(std::vector<uint32_t>& vec ,  uint32_t state_id , uint16_t index);

        constexpr static const godot::Vector3i size = godot::Vector3i(16,16,16);
        ChunkSection();
    };

    class BPalette{
    public:
        inline static BlockManager*  manager = nullptr;
        virtual BlockState* get_block_state(uint32_t id);
        virtual uint32_t get_block_state_id(uint32_t id);//根据内部ID获取State的全局ID
        virtual uint32_t get_id(BlockState* state);//获取BPalette的内部ID
        BPalette();
        virtual ~BPalette() = default;
    };

    class BPaletteMIN : public BPalette{
    protected:
        uint32_t state_index = 0;
    public:
        BPaletteMIN(BlockState* default_state);
        BlockState* get_block_state(uint32_t id) override;
        uint32_t get_id(BlockState* state) override;
        uint32_t get_block_state_id(uint32_t id) override;
        ~BPaletteMIN() override = default;
    };

    class BPaletteSMALL : public BPalette{
    protected:
        uint32_t state_indexs[16] = {};
        uint8_t used_count = 0;
    public:
        BPaletteSMALL(BlockState* default_state);
        BlockState* get_block_state(uint32_t id) override;
        uint32_t get_id(BlockState* state) override;
        uint32_t get_block_state_id(uint32_t id) override;
        ~BPaletteSMALL() override = default;
    };

    class BPaletteBIG : public BPalette{
    protected:
        uint32_t state_indexs[512] = {};
        uint16_t used_count = 0;
    public:
        BPaletteBIG(BlockState* default_state);
        BlockState* get_block_state(uint32_t id) override;
        uint32_t get_id(BlockState* state) override;
        uint32_t get_block_state_id(uint32_t id) override;
        ~BPaletteBIG() override = default;
    };

    class BPaletteGLOBAL : public BPalette{
    protected:
        uint32_t default_value;
    public:
        BPaletteGLOBAL(BlockState* default_state);
        BlockState* get_block_state(uint32_t id) override;
        uint32_t get_id(BlockState* state) override;
        uint32_t get_block_state_id(uint32_t id) override;
        ~BPaletteGLOBAL() override = default;
    };
}
