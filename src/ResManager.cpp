#include "ResManager.h"
#include "godot_cpp/classes/base_material3d.hpp"
#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/image.hpp"
#include "godot_cpp/classes/image_texture.hpp"
#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/standard_material3d.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/rect2i.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include <unordered_map>
#include "RenderManager.h"

inline uint64_t v2pack(Vector2 vec){
    return (static_cast<uint64_t>(vec.x) << 32) | (static_cast<uint64_t>(vec.y));
} 

void TextureInfo::set_image(Ref<Image> new_image){
    image = new_image;
}
Ref<Image> TextureInfo::get_image(){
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
}

ResManager:: ~ResManager(){
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("ResManager");
    }
}

void ResManager::_ready(){
    load_resources();
}


void ResManager::load_resources() {
    std::unordered_map<short , Vector2i> texture_endpoint_table;
    short endpoint_height = 0;
    short uv_index = 0;

    Ref<Image> block_material_image = Image::create_empty(BLOCK_TEX_MATERIAL_SIZE.x,BLOCK_TEX_MATERIAL_SIZE.y,false,Image::FORMAT_RGBA8);
    
    Ref<Image> cur_block_tx;
    ResourceLoader* RL = ResourceLoader::get_singleton();
    for(int i = 0 ; i < block_textures.size() ; i++){
        Ref<Resource> res_media = RL->load(block_textures[i]);
        if(!res_media.is_valid()){continue;}

        Ref<TextureInfo> info = Object::cast_to<TextureInfo>(res_media.ptr());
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

        block_uv_table[str(info -> get_texture_id())] = uv_index;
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
        block_uv_list.push_back(uv_arr);
        uv_index += 1;
    }

    //传递给RenderManager
    Engine* engine = Engine::get_singleton();
    RenderManager* RDM;
    if(engine != nullptr){
        if(engine->has_singleton("RenderManager")){
            RDM = Object::cast_to<RenderManager>(engine -> get_singleton("RenderManager"));
            if(RDM != nullptr){
                Ref<ImageTexture> img_texture = ImageTexture::create_from_image(block_material_image);
                Ref<StandardMaterial3D> material = memnew(StandardMaterial3D);
                material-> set_texture(StandardMaterial3D::TextureParam::TEXTURE_ALBEDO,img_texture);
                material->set_texture_filter(godot::BaseMaterial3D::TEXTURE_FILTER_NEAREST);
                RDM -> set_material(material);

                RDM -> set_uv_list(&block_uv_list);
                RDM -> set_uv_table(&block_uv_table);
            }
        }
    }

    is_loaded = true;
}

void ResManager::set_block_textures(TypedArray<String> bt){
    block_textures = bt;
}

TypedArray<String> ResManager::get_block_textures(){
    return block_textures;
}

void TextureInfo::_bind_methods(){
    ClassDB::bind_method(D_METHOD("get_id") , &TextureInfo::get_texture_id);
    ClassDB::bind_method(D_METHOD("set_id" , "new_id") , &TextureInfo::set_texture_id);
    ADD_PROPERTY(PropertyInfo(Variant::STRING , "texture_id" ) , "set_id" , "get_id");

    ClassDB::bind_method(D_METHOD("get_image") , &TextureInfo::get_image);
    ClassDB::bind_method(D_METHOD("set_image" , "new_image") , &TextureInfo::set_image);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "image" , godot::PROPERTY_HINT_RESOURCE_TYPE , "Image") , "set_image" , "get_image");
}

void ResManager::_bind_methods(){
    ClassDB::bind_method(D_METHOD("get_block_textures") , &ResManager::get_block_textures);
    ClassDB::bind_method(D_METHOD("set_block_textures" , "new_block_textures") , &ResManager::set_block_textures);

    ADD_PROPERTY(PropertyInfo(Variant::ARRAY , "block_textures" , godot::PROPERTY_HINT_ARRAY_TYPE , "String") , "set_block_textures" , "get_block_textures");
}