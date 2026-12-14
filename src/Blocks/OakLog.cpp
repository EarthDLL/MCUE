#include "OakLog.h"
#include "Block.h"

OakLog::OakLog(){
    id = "minecraft:oak_log";
    solid_type = SolidType::FULL;
    block_face = BlockFace{BlockFace::get_full_block_face("Oak_log","Oak_log","Oak_log","Oak_log","Oak_log_top","Oak_log_top")};

}