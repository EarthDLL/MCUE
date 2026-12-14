

#include "Block.h"
#include <cstdint>

namespace minecraft{
    class BlockType;
    class BlockState;

    class BlockPropertyWrapper{
        public:
        class WrapperValue{
            uint64_t value = -1;

            public:
            bool operator==(WrapperValue& goal_wapper){
                return goal_wapper.value == value;
            }
                
            WrapperValue(uint64_t p_value);
        };

        private:

        BlockType* block_type = nullptr;
        BlockState* block_state = nullptr;

        public:
        WrapperValue get_state_value(std::string property_name);
        template<typename T>
        WrapperValue get_fixes_value(std::string property_name , T value);
        BlockPropertyWrapper(BlockType* p_type , BlockState* p_state);
    };
}
