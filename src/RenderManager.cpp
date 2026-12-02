#include "RenderManager.h"
#include "Chunk.h"
#include "ChunkManager.h"
#include "ResManager.h"
#include "Block.h"
#include "godot_cpp/classes/array_mesh.hpp"
#include "godot_cpp/classes/base_material3d.hpp"
#include "godot_cpp/classes/control.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/classes/mesh.hpp"
#include "godot_cpp/classes/mesh_instance3d.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/time.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/array.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/callable_method_pointer.hpp"
#include "godot_cpp/variant/packed_vector3_array.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/string_name.hpp"
#include "godot_cpp/variant/utility_functions.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <vector>

static const Vector3 CUBE_VEC[] = {
    Vector3(0,1,0) , Vector3(1,1,0) , Vector3(0,1,1), Vector3(1,1,1) , Vector3(0,0,0) , Vector3(1,0,0) , Vector3(0,0,1), Vector3(1,0,1)
}; 

Time* RenderManager::TIME = nullptr;
Engine* RenderManager::ENGINE = nullptr;
ChunkManager* RenderManager::CM = nullptr;

void RenderManager::_ready(){

}

void RenderManager::set_player(Node3D* p){
    player = ObjRef<Node3D>(p);
}

Ref<BaseMaterial3D> RenderManager::get_material(){
    return material;
}
void RenderManager::set_material(Ref<BaseMaterial3D> new_material){
    material = new_material;
}

void RenderManager::set_uv_list(std::vector<PackedVector2Array>* n){
    uv_list = n;
};

void RenderManager::set_uv_table(std::unordered_map<std::string , int>* n){
    uv_table = n;
};

RenderManager::RenderManager(){

    //注册单例
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> register_singleton("RenderManager" , this);
    }
    //初始化
    render_pool.reserve(512);
}

RenderManager::~RenderManager(){
    //注销单例
    Engine* engine = Engine::get_singleton();
    if(engine != nullptr){
        engine -> unregister_singleton("RenderManager");
    }
}


void RenderManager::_physics_process(double _delta){
    if(!is_loaded){
        if(ResManager::is_loaded && BlockManager::is_loaded){
            set_physics_process(false);
            render_thread = memnew(Thread);
            render_thread->start(callable_mp(this ,&RenderManager::initialize));
        }
        return;
    }
    
    if(ENGINE -> get_physics_frames() % 60 != 0){return;}
    if(render_thread.is_valid()){
        if(!render_thread->is_alive()){
            render_thread->wait_to_finish();
            render_thread = nullptr;
        }
    }
    if(player.is_instance_valid() && render_thread.is_null()){
        render_pool.clear();

        Vector3 pos = player.get_object() -> get_position();
        Vector3i from_index = Vector3i(pos/16);
        Vector2i from = Vector2i(from_index.x - view_range , from_index.z - view_range);
        Vector2i to = Vector2i(from_index.x + view_range , from_index.z + view_range);
        //删除
        for(auto it = render_infos.begin() ; it != render_infos.end() ;){
            if(!it -> second.is_center_rendered){++it;continue;}
            Vector2i index = it -> first;
            if(index.x < from.x || index.x > to.x || index.y < from.y || index.y > to.y){
                it -> second.instance -> queue_free();
                it = render_infos.erase(it);
            }else{
                ++it;
            }
        }
        UtilityFunctions::print("Render Count" , render_infos.size());

        //渲染
        for(int x = from.x ; x <= to.x;x++){
            for(int y = from.y ; y <= to.y;y++){
                auto index = Vector2i(x,y);
                CM->ticket(index , 2000);
                if(render_infos[index].is_center_rendered){continue;}
                Chunk* chunk = CM->get_pin_chunk_ptr(index,LOCK_SYMBOL);
                if(chunk != nullptr){
                    render_pool.push_back(chunk);
                }
            }
        }
        render_thread = memnew(Thread);
        render_thread->start(callable_mp(this,&RenderManager::render));
    }
}

void RenderManager::initialize(){
    block_start_uv.clear();
    block_start_uv.resize(BlockManager::block_type_count + 1);
    block_start_uv[0] = -1;
    block_uvs.clear();

    int cur_index = 0;
    for(int i = 1 ; i <= BlockManager::block_type_count ; i++){
        Ref<Block> info = BlockManager::block_infos[i];
        if(info.is_null()){UtilityFunctions::print("ERR INFO");continue;}
        block_start_uv[info -> get_inner_id()] = cur_index;

        //固体方块(六个面)
        if(info -> get_solid()){
            Ref<BlockFace> face = info -> get_block_face();
            if(face.is_null() || face -> get_texture_ids_ptr() -> size() == 0){
                block_uvs.push_back((*uv_table)["Miss"]);
            }else{
                auto texture_ids = face -> get_texture_ids_ptr();
                block_uvs.push_back((*uv_table)[ (*uv_table).count((*texture_ids)[0]) ? (*texture_ids)[0] : "Miss"]);
            }
            for(int j = 0; j < 5 ; j++){
                block_uvs.push_back(block_uvs[cur_index]);
            }
            cur_index+=6;
        }else{
            //TODO
        }
    }

    TIME = Time::get_singleton();
    ENGINE = Engine::get_singleton();
    CM = dynamic_cast<ChunkManager*>(ENGINE -> get_singleton("ChunkManager"));
    if(CM == nullptr){WARN("CM not exists!");return;}

    is_loaded = true;
    call_deferred("set_physics_process" , true);
}

void RenderManager::render_chunk(Chunk* chunk){
    Array surface_array = Array();
    surface_array.resize(Mesh::ARRAY_MAX);

    PackedVector3Array vertexs = PackedVector3Array();
    std::vector<Vector3> vertex_vec;
    PackedVector2Array uvs_vec;
    vertex_vec.reserve(65535);

    Vector3i chunk_size = chunk -> size;
    Vector2i chunk_index = chunk -> index;
    auto solid_mask = chunk -> get_solid_mask_ptr();

    int face_count = 0;
    for(short y = 0; y < chunk_size.y ; y++){
        for(short z = 1; z < chunk_size.z-1 ; z++){
            for(short x = 1; x < chunk_size.x-1 ; x++){
                unsigned short id = chunk -> get_block_id(x,y,z);
                if(id != 0){
                    Vector3 base_pos = Vector3(chunk_index.x * chunk_size.x + x , y +1 , chunk_index.y * chunk_size.z + z);
                    int block_index = 0;
                    block_index = chunk -> get_mask_index(x-1 , y , z);
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id] + 2]]);
                    }
                    block_index += 2;
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id] + 3]]);
                    }
                    block_index = chunk -> get_mask_index(x , y+1 , z);
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id]]]);
                    }
                    block_index = chunk -> get_mask_index(x , y-1 , z);
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id] + 1]]);
                    }
                    block_index = chunk -> get_mask_index(x , y , z-1);
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id] + 4]]);
                    }
                    block_index = chunk -> get_mask_index(x , y , z+1);
                    if((~(*solid_mask)[block_index >> 6] & (1ULL << (block_index & 63))) != 0){
                        vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                        vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                        uvs_vec.append_array((*uv_list)[block_uvs[block_start_uv[id] + 5]]);
                    }
                }
            }
        }
    }


    vertexs.resize(static_cast<int>(vertex_vec.size()));
    std::copy(vertex_vec.begin(),vertex_vec.end(),vertexs.ptrw());

    surface_array[Mesh::ARRAY_VERTEX] = vertexs;
    surface_array[Mesh::ARRAY_TEX_UV] = uvs_vec;
    MeshInstance3D* mesh_node = memnew(MeshInstance3D);
    ArrayMesh* mesh = memnew(ArrayMesh);
    mesh->add_surface_from_arrays(Mesh::PRIMITIVE_TRIANGLES , surface_array);
    mesh_node -> set_mesh(mesh);
    mesh_node-> set_material_override(material);
    call_deferred("add_child" , mesh_node);

    render_infos[chunk->index].instance = mesh_node;
    render_infos[chunk->index].is_center_rendered = true;
}

void RenderManager::render(){
    UtilityFunctions::print("start rendering...\n" , TIME -> get_ticks_msec());
    for( auto chunk : render_pool ){
        render_chunk(chunk);
        CM -> unpin_chunk(chunk -> index , LOCK_SYMBOL);
    }

    UtilityFunctions::print("Finish rendering...\n" , TIME -> get_ticks_msec());
}

void RenderManager::_bind_methods(){
    ClassDB::bind_method(D_METHOD("render") , &RenderManager::render);
    ClassDB::bind_method(D_METHOD("get_material") , &RenderManager::get_material);
    ClassDB::bind_method(D_METHOD("set_material" , "material") , &RenderManager::set_material);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT , "material" , godot::PROPERTY_HINT_RESOURCE_TYPE , "BaseMaterial3D") , "set_material" , "get_material");
}