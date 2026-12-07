#include "../Chunk.h"
#include <cstdint>

namespace minecraft{
    struct SectionConatiner{
        public:
            ChunkSection* container[3][3][3];
            uint8_t edge_data;
    };
}