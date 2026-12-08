#include "../Chunk.h"
#include "godot_cpp/variant/vector2i.hpp"

namespace minecraft{
    struct SectionConatiner{
        public:
            ChunkSection* container[3][3][3];
            godot::Vector2i chunk_index = Vector2i();
    };
}