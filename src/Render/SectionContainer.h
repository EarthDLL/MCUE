#include "Level/Chunk/ChunkSection.h"
#include "godot_cpp/variant/vector2i.hpp"
#include <cstdint>

namespace minecraft{
    struct SectionConatiner{
        public:
            ChunkSection* container[3][3][3];
            godot::Vector2i chunk_index = godot::Vector2i();

            
    };
}