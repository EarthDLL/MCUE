#include "Blocks/Block.h"
#include "BlockPropertyWrapper.h"
#include <cstdint>

using namespace minecraft;

BlockPropertyWrapper::WrapperValue::WrapperValue(uint64_t p_value){
    value = p_value;
}

BlockPropertyWrapper::BlockPropertyWrapper(BlockType* p_type , BlockState* p_state):
    block_type(p_type) , block_state(p_state){

}

BlockPropertyWrapper::WrapperValue BlockPropertyWrapper::get_state_value(std::string property_name){
    auto property = block_type -> get_property(property_name);
    if(property != nullptr){
        return {block_state -> get_value(property -> index)};
    }
    return {uint64_t(-1)};
}
template<typename T>
BlockPropertyWrapper::WrapperValue BlockPropertyWrapper::get_fixes_value(std::string property_name , T value){
    auto property = block_type -> get_property(property_name);
    if(property != nullptr){
        return {property->get_value_index(value)};
    }

    return {uint64_t(-1)};
}