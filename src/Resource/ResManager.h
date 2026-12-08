#include "godot_cpp/classes/image.hpp"
#include "godot_cpp/classes/image_texture.hpp"
#include "godot_cpp/classes/node.hpp"
#include "godot_cpp/classes/resource.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/standard_material3d.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/rect2i.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/typed_array.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include <unordered_map>
#include <vector>
#include "Render/RenderManager.h"

namespace minecraft{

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
    GDCLASS(ResManager,Node)
protected:
    const Vector2i BLOCK_TEX_MATERIAL_SIZE = Vector2i(1024 , 1024);

    Thread* load_thread;
    godot::TypedArray<String> block_textures;

    std::unordered_map<std::string , int> block_uv_table;
    std::vector<PackedVector2Array> block_uv_list;

    void load_resources();
    ResManager();
    ~ResManager();
public:
    void _ready() override;
    void set_block_textures(godot::TypedArray<String> bt);
    godot::TypedArray<String> get_block_textures();
    static void _bind_methods();

    inline static bool is_loaded = false;
};

}