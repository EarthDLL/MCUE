#pragma once

#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/image.hpp"
#include "godot_cpp/classes/image_texture.hpp"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/standard_material3d.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/rect2i.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <string>

namespace minecraft{

class DimensionInfo;
class World;

using Resource = godot::Resource;
using Image = godot::Image;
using String = godot::String;
using Node = godot::Node;
using Vector2 = godot::Vector2;
using ClassDB = godot::ClassDB;
using Variant = godot::Variant;
using ImageTexture = godot::ImageTexture;
using StandardMaterial3D = godot::StandardMaterial3D;
using Rect2i = godot::Rect2i;
using ResourceLoader = godot::ResourceLoader;
using PackedVector2Array = godot::PackedVector2Array;
using Vector2i = godot::Vector2i;
using Engine = godot::Engine;


class TextureInfo : public Resource {
    GDCLASS(TextureInfo , Resource);
protected:
    godot::Ref<Image> image;
    String texture_id;
public:
    void set_image(godot::Ref<Image> new_image);
    godot::Ref<Image> get_image();
    void set_texture_id(String new_id);
    String get_texture_id();
    static void _bind_methods();
};

class ResManager : public Node {
    friend World;

    GDCLASS(ResManager,Node)
protected:
    const Vector2i BLOCK_TEX_MATERIAL_SIZE = Vector2i(1024 , 1024);

    godot::Thread* load_thread;

    
    inline static ResManager* singleton;

    //渲染
    std::unordered_map<std::string , uint32_t> solid_block_uv_table;
    std::vector<PackedVector2Array> solid_block_uv_list;
    godot::Ref<godot::StandardMaterial3D> solid_block_material;
    std::vector<godot::Ref<DimensionInfo>> dimension_infos;

public:
    ResManager();
    ~ResManager();

    void _ready() override;
    void load_resources();
    void load_solid_blocks_material();
    void load_dimensions();

    //渲染
    std::unordered_map<std::string , uint32_t>* get_solid_block_uv_table();
    std::vector<PackedVector2Array>* get_solid_block_uv_list();
    godot::Ref<godot::StandardMaterial3D> get_solid_block_material();

    static void _bind_methods();
    static ResManager* get_singleton();

    inline static bool is_loaded = false;
};

}