#include "RenderManager.h"
#include "Level/Dimension/Dimension.h"
#include "Level/World.h"
#include "Main/Client.h"
#include "Level/Chunk/ChunkSection.h"
#include "Resource/ResManager.h"
#include "Level/Chunk/Chunk.h"
#include "Level/Chunk/ChunkManager.h"
#include "Blocks/Block.h"
#include "Blocks/BlockManager.h"
#include "Tool/SettingGetter.h"
#include "Tool/Tool.h"
#include "godot_cpp/classes/array_mesh.hpp"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/environment.hpp"
#include "godot_cpp/classes/mesh_instance3d.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/world_environment.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/variant/array.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/callable_method_pointer.hpp"
#include "godot_cpp/variant/packed_vector3_array.hpp"
#include "godot_cpp/variant/packed_vector2_array.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/string_name.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector2.hpp"
#include "godot_cpp/variant/vector2i.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "godot_cpp/variant/vector3i.hpp"
#include <algorithm>
#include <vector>

namespace minecraft{

static const Vector3 CUBE_VEC[] = {
    Vector3(0,1,0) , Vector3(1,1,0) , Vector3(0,1,1), Vector3(1,1,1) , Vector3(0,0,0) , Vector3(1,0,0) , Vector3(0,0,1), Vector3(1,0,1)
};

void RenderManager::_ready(){
    view_range = std::clamp(godot::SettingGetter::get_setting<int>("minecraft/render/view_range" , godot::Variant(view_range)) , 0 , 256);
}


godot::Ref<BaseMaterial3D> RenderManager::get_material(){
    return material;
}
void RenderManager::set_material(godot::Ref<BaseMaterial3D> new_material){
    material = new_material;
}

void RenderManager::set_uv_list(std::vector<PackedVector2Array>* n){
    uv_list = n;
};

void RenderManager::set_uv_table(std::unordered_map<std::string , int>* n){
    uv_table = n;
};

void RenderManager::set_camera(godot::Camera3D* p_camera){
    camera = p_camera;
}


RenderManager::RenderManager(){
    //初始化
    render_pool.reserve(512);
}

RenderManager::~RenderManager(){
}

Client* RenderManager::get_client(){
    return client;
}

void RenderManager::set_client(Client* p_client){
    client = p_client;
}

void RenderManager::init_by_dimension(godot::Ref<DimensionInfo> dimension_info){
    auto client = get_client();
    if(client == nullptr){WARN("Client was nullptr!") return;}
    auto world = client -> get_world();
    if(client == nullptr){WARN("World was nullptr!") return;}
    Dimension* di = world -> get_dimension(dimension_info->get_id().utf8().get_data());
    if(di == nullptr){WARN("Dimension was Not Founded!") return;}
    
    CM = di -> get_chunk_manager();
    //TODO:清理目前的区块

    //全局环境
    auto raw_res = LOAD(dimension_info->get_env().utf8().get_data());
    godot::Ref<godot::Environment> env = raw_res;
    if(env.is_valid()){
        godot::WorldEnvironment* environment = memnew(godot::WorldEnvironment);
        environment->set_environment(env);
        add_child(environment);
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
    if(CM == nullptr){return;}
    
    if(ENGINE -> get_physics_frames() % 20 != 0){return;}
    if(render_thread.is_valid()){
        if(!render_thread->is_alive()){
            render_thread->wait_to_finish();
            render_thread = nullptr;
        }
    }
    if(camera != nullptr && render_thread.is_null()){
        render_pool.clear();

        Vector3 pos = camera -> get_position();
        Vector3i from_index = Vector3i(pos/16);
        render_from = Vector2i(from_index.x - view_range , from_index.z - view_range);
        render_to = Vector2i(from_index.x + view_range , from_index.z + view_range);
        //删除
        for(auto it = render_infos.begin() ; it != render_infos.end() ;){
            if(!it -> second.is_center_rendered){++it;continue;}
            Vector2i index = it -> first;
            if(index.x < render_from.x || index.x > render_to.x || index.y < render_from.y || index.y > render_to.y){
                if(it -> second.instance != nullptr){it -> second.instance -> queue_free();}
                it = render_infos.erase(it);
            }else{
                ++it;
            }
        }
        UtilityFunctions::print("Render Count" , render_infos.size());

        //渲染
        for(int x = render_from.x; x <= render_to.x;x++){
            for(int y = render_from.y; y <= render_to.y;y++){
                auto index = Vector2i(x,y);
                CM->ticket(index , 2000);

                Chunk* chunk = CM->get_pin_chunk_ptr(index,LOCK_SYMBOL);
                if(chunk == nullptr){continue;}

                auto render_info = render_infos[index];
                if(render_info.is_center_rendered && render_info.is_edge_rendered == 15){continue;}//15 - 4个二进制1

                if(!render_info.is_center_rendered || 
                    ((render_info.is_edge_rendered & 1) == 0) && (CM -> get_pin_chunk_ptr(Vector2i(x-1,y) , LOCK_SYMBOL) != nullptr) ||
                    ((render_info.is_edge_rendered & (1 << 1)) == 0) && (CM -> get_pin_chunk_ptr(Vector2i(x+1,y) , LOCK_SYMBOL) != nullptr) ||
                    ((render_info.is_edge_rendered & (1 << 2)) == 0) && (CM -> get_pin_chunk_ptr(Vector2i(x,y-1) , LOCK_SYMBOL) != nullptr) ||
                    ((render_info.is_edge_rendered & (1 << 3)) == 0) && (CM -> get_pin_chunk_ptr(Vector2i(x,y+1) , LOCK_SYMBOL) != nullptr)
                ){
                    render_pool.push_back(chunk);
                }
            }
        }
        render_thread = memnew(Thread);
        render_thread->start(callable_mp(this,&RenderManager::launch_render));
    }
}

void RenderManager::initialize(){
    //处理资源
    auto RSM = ResManager::get_singleton();
    if(RSM == nullptr){return;}
    material = RSM -> get_full_block_material();
    uv_list = RSM -> get_full_block_uv_list();
    uv_table = RSM -> get_full_block_uv_table();


    //清理数据
    block_start_uv.clear();
    block_start_uv.resize(BlockManager::block_state_count + 1);
    block_start_uv[0] = -1;
    block_uvs.clear();

    int cur_index = 0;
    for(int i = 0 ; i < BlockManager::block_state_count ; ++i){
        BlockState* state = &(BlockManager::block_states[i]);
        if(state == nullptr){UtilityFunctions::print("[RDM]ERR INFO");continue;}
        block_start_uv[i] = cur_index;

        //固体方块(六个面)
        if(state -> solid_type == Block::FULL){

            BlockFace* face = state -> get_block_type() -> block -> get_block_face();
            if(face == nullptr || face -> get_texture_ids_ptr() -> size() == 0){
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

BlockState* get_state_from_container(SectionConatiner* container , int x ,int y ,int z){
    x += 16;
    y += 16;
    z += 16;
    return container -> container[y/16][x/16][z/16] -> get_block_state(x%16,y%16,z%16);
}

void RenderManager::render_chunk(Chunk* chunk , ChunkRenderInfo& info ){
    if(info.is_center_rendered && info.instance != nullptr){info.instance -> queue_free();info.instance = nullptr;}

    Array final_surface = Array();
    final_surface.resize(Mesh::ARRAY_MAX);
    PackedVector3Array vertexs = PackedVector3Array();
    PackedVector2Array uvs = PackedVector2Array();
    for(int i = 0; i < chunk -> section_count;++i){
        vertexs.append_array(info.mesh_data[i][Mesh::ARRAY_VERTEX]);
        uvs.append_array(info.mesh_data[i][Mesh::ARRAY_TEX_UV]);
    }

    if(uvs.size() > 0){
        final_surface[Mesh::ARRAY_VERTEX] = vertexs;
        final_surface[Mesh::ARRAY_TEX_UV] = uvs;

        MeshInstance3D* mesh_node = memnew(MeshInstance3D);
        godot::Ref<godot::ArrayMesh> mesh = memnew(ArrayMesh);
        mesh->add_surface_from_arrays(Mesh::PRIMITIVE_TRIANGLES , final_surface);
        mesh_node -> set_mesh(mesh);
        mesh_node-> set_material_override(material);
        //mesh_node -> set_position(Vector3(0,0,0));
        call_deferred("add_child" , mesh_node);

        info.instance = mesh_node;
        info.is_center_rendered = true;
    }
}

void RenderManager::render_section(ChunkRenderInfo& info , SectionConatiner* container , int index){
    Array surface_array = Array();
    surface_array.resize(Mesh::ARRAY_MAX);

    PackedVector3Array vertexs = PackedVector3Array();
    PackedVector2Array uvs = PackedVector2Array();
    std::vector<Vector3> vertex_vec;
    
    vertex_vec.reserve(65535);

    Vector2i chunk_index = container -> chunk_index;

    int face_count = 0;
    for(short y = 0; y < 16 ; y++){
    for(short z = 0; z < 16 ; z++){
    for(short x = 0; x < 16 ; x++){
        BlockState* state = get_state_from_container(container , x , y , z);

        if(state->solid_type != Block::AIR){
            Vector3 base_pos = Vector3(chunk_index.x * 16 + x , y + index*16 , chunk_index.y * 16 + z);
            BlockState* next_state = get_state_from_container(container , x-1 , y , z);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id] + 2]]);
            }
            next_state = get_state_from_container(container , x+1 , y , z);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id] + 3]]);
            }
            next_state = get_state_from_container(container , x , y+1 , z);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id]]]);
            }
            next_state = get_state_from_container(container , x , y-1 , z);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id] + 1]]);
            }
            next_state = get_state_from_container(container , x , y , z-1);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                vertex_vec.push_back(base_pos + CUBE_VEC[0]);
                vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                vertex_vec.push_back(base_pos + CUBE_VEC[4]);
                vertex_vec.push_back(base_pos + CUBE_VEC[5]);
                vertex_vec.push_back(base_pos + CUBE_VEC[1]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id] + 4]]);
            }
            next_state = get_state_from_container(container , x , y , z+1);
            if(next_state -> solid_type != Block::FULL){
                vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                vertex_vec.push_back(base_pos + CUBE_VEC[3]);
                vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                vertex_vec.push_back(base_pos + CUBE_VEC[7]);
                vertex_vec.push_back(base_pos + CUBE_VEC[6]);
                vertex_vec.push_back(base_pos + CUBE_VEC[2]);
                uvs.append_array((*uv_list)[block_uvs[block_start_uv[state -> id] + 5]]);
            }
        }
    }}}

    vertexs.resize(static_cast<int>(vertex_vec.size()));
    std::copy(vertex_vec.begin(),vertex_vec.end(),vertexs.ptrw());

    surface_array[Mesh::ARRAY_VERTEX] = vertexs;
    surface_array[Mesh::ARRAY_TEX_UV] = uvs;
    info.mesh_data[index] = surface_array;
}

void RenderManager::launch_render(){
    UtilityFunctions::print("start rendering...\n" , TIME -> get_ticks_msec());
    for( auto chunk : render_pool ){
        //处理信息
        auto& render_info = render_infos[chunk -> chunk_index];
        render_info.mesh_data.resize(chunk -> section_count);
        render_info.is_edge_rendered = 0;

        //获取临近区块
        Chunk* edge_chunks[4];
        edge_chunks[0] = CM -> get_pin_chunk_ptr(chunk -> chunk_index - Vector2i(1,0) , LOCK_SYMBOL);
        edge_chunks[1] = CM -> get_pin_chunk_ptr(chunk -> chunk_index + Vector2i(1,0) , LOCK_SYMBOL);
        edge_chunks[2] = CM -> get_pin_chunk_ptr(chunk -> chunk_index - Vector2i(0,1) , LOCK_SYMBOL);
        edge_chunks[3] = CM -> get_pin_chunk_ptr(chunk -> chunk_index + Vector2i(0,1) , LOCK_SYMBOL);

        //调制边缘信息
        if(edge_chunks[0] != nullptr){render_info.is_edge_rendered |= (1 << 0);}
        if(edge_chunks[1] != nullptr){render_info.is_edge_rendered |= (1 << 1);}
        if(edge_chunks[2] != nullptr){render_info.is_edge_rendered |= (1 << 2);}
        if(edge_chunks[3] != nullptr){render_info.is_edge_rendered |= (1 << 3);}

        //构建Section
        for(int i = 0;i < chunk->section_count;i++){
            SectionConatiner container{};
            container.chunk_index = chunk -> chunk_index;
            container.container[1][1][1] = &(chunk -> sections[i]);
            container.container[0][1][1] = (i > 0) ? &(chunk -> sections[i-1]) : CM -> get_empty_section();
            container.container[2][1][1] = (i < chunk->section_count-1) ? &(chunk -> sections[i+1]) : CM -> get_empty_section();
            if(edge_chunks[0] != nullptr){
                container.container[1][0][1] = &(edge_chunks[0] -> sections[i]);
            }else{container.container[1][0][1] = CM -> get_empty_section();}
            if(edge_chunks[1] != nullptr){
                container.container[1][2][1] = &(edge_chunks[1] -> sections[i]);
            }else{container.container[1][2][1] = CM -> get_empty_section();}
            if(edge_chunks[2] != nullptr){
                container.container[1][1][0] = &(edge_chunks[2] -> sections[i]);
            }else{container.container[1][1][0] = CM -> get_empty_section();}
            if(edge_chunks[3] != nullptr){
                container.container[1][1][2] = &(edge_chunks[3] -> sections[i]);
            }else{container.container[1][1][2] = CM -> get_empty_section();}
            render_section(render_info , &container, i);
        }

        //构建区块
        render_chunk(chunk , render_info);
    }

    //解除区块锁
    for(int x = render_from.x -1 ; x <= render_to.x +1;x++){
        for(int y = render_from.y -1  ; y <= render_to.y + 1;y++){
            auto index = Vector2i(x,y);
            CM -> unpin_chunk(index , LOCK_SYMBOL);
        }
    }

    UtilityFunctions::print("Finish rendering...\n" , TIME -> get_ticks_msec());
}

void RenderManager::_bind_methods(){}

}