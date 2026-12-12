#include "DimensionInfo.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
// --- Info ---

using namespace minecraft;

void DimensionInfo::set_noise(godot::String p_noise) {
    noise_path = p_noise;
}
godot::String DimensionInfo::get_noise() const {
    return noise_path;
}

void DimensionInfo::set_env(godot::String p_env) {
    env_path = p_env;
}
godot::String DimensionInfo::get_env() const {
    return env_path;
}

void DimensionInfo::set_height(uint16_t p_height) {
    height = p_height;
}
uint16_t DimensionInfo::get_height() const {
    return height;
}

void DimensionInfo::set_id(godot::String p_id) {
    id = p_id;
}
godot::String DimensionInfo::get_id() const {
    return id;
}

void DimensionInfo::set_base_line(int p_base_line) {
    base_line = p_base_line;
}
int DimensionInfo::get_base_line() const {
    return base_line;
}

bool DimensionInfo::get_default(){
    return is_default;
}
void DimensionInfo::set_default(bool p_default){
    is_default = p_default;
}

void DimensionInfo::_bind_methods(){
    ClassDB::bind_method(godot::D_METHOD("set_noise", "noise"), &DimensionInfo::set_noise);
    ClassDB::bind_method(godot::D_METHOD("get_noise"), &DimensionInfo::get_noise);

    ClassDB::bind_method(godot::D_METHOD("set_height", "height"), &DimensionInfo::set_height);
    ClassDB::bind_method(godot::D_METHOD("get_height"), &DimensionInfo::get_height);

    ClassDB::bind_method(godot::D_METHOD("set_id", "id"), &DimensionInfo::set_id);
    ClassDB::bind_method(godot::D_METHOD("get_id"), &DimensionInfo::get_id);

    ClassDB::bind_method(godot::D_METHOD("set_base_line", "base_line"), &DimensionInfo::set_base_line);
    ClassDB::bind_method(godot::D_METHOD("get_base_line"), &DimensionInfo::get_base_line);

    ClassDB::bind_method(godot::D_METHOD("set_env" , "env") , &DimensionInfo::set_env);
    ClassDB::bind_method(godot::D_METHOD("get_env") , &DimensionInfo::get_env);

    ClassDB::bind_method(godot::D_METHOD("set_default" , "p_default") , &DimensionInfo::set_default);
    ClassDB::bind_method(godot::D_METHOD("is_default") , &DimensionInfo::get_default);

    // 注册属性，让 Godot 编辑器 / GDScript 能识别
    ADD_PROPERTY(godot::PropertyInfo(Variant::STRING, "noise_path"), "set_noise", "get_noise");
    ADD_PROPERTY(godot::PropertyInfo(Variant::INT, "height"), "set_height", "get_height");
    ADD_PROPERTY(godot::PropertyInfo(Variant::STRING, "id"), "set_id", "get_id");
    ADD_PROPERTY(godot::PropertyInfo(Variant::INT, "base_line"), "set_base_line", "get_base_line");
    ADD_PROPERTY(godot::PropertyInfo(Variant::BOOL , "is_default") , "set_default" , "is_default");
    ADD_PROPERTY(godot::PropertyInfo(Variant::STRING , "environment_path" ), "set_env" , "get_env");
}