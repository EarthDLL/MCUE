#include "ResManager.h"
#include "Level/Dimension/DimensionInfo.h"
#include "godot_cpp/classes/base_material3d.hpp"
#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/image.hpp"
#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/standard_material3d.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/rect2i.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include <cstdint>
#include <unordered_map>

namespace minecraft{

inline uint64_t v2pack(Vector2 vec){
    return (static_cast<uint64_t>(vec.x) << 32) | (static_cast<uint64_t>(vec.y));
} 

void TextureInfo::set_image(godot::Ref<Image> new_image){
    image = new_image;
}
godot::Ref<Image> TextureInfo::get_image(){
    return image;
}
void TextureInfo::set_texture_id(String new_id){
    texture_id = new_id;
}
String TextureInfo::get_texture_id(){
    return texture_id;
}

//----------------------------

ResManager :: ResManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> register_singleton("ResManager" , this);
    }

    singleton = this;
}

ResManager:: ~ResManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("ResManager");
    }
}

void ResManager::_ready(){

}

ResManager* ResManager::get_singleton(){
    return singleton;
}

void ResManager::load_resources(){
    load_solid_blocks_material();
    load_dimensions();
}

void ResManager::load_dimensions(){
    godot::ResourceLoader* RL = godot::ResourceLoader::get_singleton();
    godot::String path = "res://Data/Dimensions/";
    auto names = RL -> list_directory(path);

    for(auto file_name : names){
        if(file_name.ends_with("\\")){continue;}

        auto raw_res = RL -> load(path + file_name);
        godot::Ref<DimensionInfo> info = raw_res;
        if(!info.is_valid()){continue;}

        dimension_infos.push_back(info);
    }
}

void ResManager::load_solid_blocks_material() {
    std::unordered_map<short , Vector2i> texture_endpoint_table;
    short endpoint_height = 0;
    short uv_index = 0;

    godot::Ref<Image> block_material_image = Image::create_empty(BLOCK_TEX_MATERIAL_SIZE.x,BLOCK_TEX_MATERIAL_SIZE.y,false,Image::FORMAT_RGBA8);
    godot::Ref<Image> cur_block_tx;

    ResourceLoader* RL = ResourceLoader::get_singleton();
    const String info_path = "res://Resources/TextureInfos/Blocks/";
    auto list = RL -> list_directory(info_path);

    for(auto path : list){
        if(path.ends_with("/")){continue;}

        godot::Ref<Resource> res_media = RL->load(info_path + path);
        if(!res_media.is_valid()){continue;}

        godot::Ref<TextureInfo> info = Object::cast_to<TextureInfo>(res_media.ptr());
        cur_block_tx = info -> get_image();
        if(cur_block_tx == nullptr){continue;}
        //贴图满足条件
        if( cur_block_tx -> get_height() != cur_block_tx -> get_width() || cur_block_tx->get_height() % 16 != 0){continue;}

        short height = cur_block_tx -> get_height();
        if(texture_endpoint_table.count(height) == 0){
            texture_endpoint_table.emplace(height , Vector2i(0,endpoint_height));
            endpoint_height += height;
        }else if(texture_endpoint_table[height].x + height > BLOCK_TEX_MATERIAL_SIZE.x){
            texture_endpoint_table[height].x = 0;
            texture_endpoint_table[height].y = endpoint_height;
            endpoint_height += height;
        }

        //贴入贴图
        Vector2 start_point(texture_endpoint_table[height]);
        if(cur_block_tx->is_compressed()){cur_block_tx->decompress();}
        if(cur_block_tx -> get_format() != Image::FORMAT_RGBA8){cur_block_tx -> convert(Image::FORMAT_RGBA8);}
        block_material_image->blit_rect(cur_block_tx , Rect2i(Vector2i() , cur_block_tx->get_size()) , texture_endpoint_table[height]);
        texture_endpoint_table[height].x += height;

        solid_block_uv_table[info -> get_texture_id().utf8().get_data()] = uv_index;
        PackedVector2Array uv_arr;
        uv_arr.append(Vector2(start_point / BLOCK_TEX_MATERIAL_SIZE));
        start_point.x += height;
        uv_arr.append(Vector2(start_point / BLOCK_TEX_MATERIAL_SIZE));
        start_point.y += height;
        uv_arr.append(Vector2(start_point / BLOCK_TEX_MATERIAL_SIZE));
        uv_arr.append(uv_arr[2]);
        start_point.x -= height;
        uv_arr.append(Vector2(start_point / BLOCK_TEX_MATERIAL_SIZE));
        uv_arr.append(uv_arr[0]);
        solid_block_uv_list.push_back(uv_arr);
        uv_index += 1;
    }

    //生成着色器
    godot::Ref<ImageTexture> img_texture = ImageTexture::create_from_image(block_material_image);
    solid_block_material = memnew(StandardMaterial3D);
    solid_block_material-> set_texture(StandardMaterial3D::TextureParam::TEXTURE_ALBEDO,img_texture);
    solid_block_material-> set_texture_filter(godot::BaseMaterial3D::TEXTURE_FILTER_NEAREST);
    
    is_loaded = true;
}

std::unordered_map<std::string , uint32_t>* ResManager::get_solid_block_uv_table(){
    return &solid_block_uv_table;
}
std::vector<PackedVector2Array>* ResManager::get_solid_block_uv_list(){
    return &solid_block_uv_list;
}
godot::Ref<godot::StandardMaterial3D> ResManager::get_solid_block_material(){
    return solid_block_material;
}


void TextureInfo::_bind_methods(){
    ClassDB::bind_method(godot::D_METHOD("get_id") , &TextureInfo::get_texture_id);
    ClassDB::bind_method(godot::D_METHOD("set_id" , "new_id") , &TextureInfo::set_texture_id);
    ADD_PROPERTY(godot::PropertyInfo(Variant::STRING , "texture_id" ) , "set_id" , "get_id");

    ClassDB::bind_method(godot::D_METHOD("get_image") , &TextureInfo::get_image);
    ClassDB::bind_method(godot::D_METHOD("set_image" , "new_image") , &TextureInfo::set_image);
    ADD_PROPERTY(godot::PropertyInfo(Variant::OBJECT , "image" , godot::PROPERTY_HINT_RESOURCE_TYPE , "Image") , "set_image" , "get_image");
}

void ResManager::_bind_methods(){

}

}