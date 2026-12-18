#include "Init.h"
#include "Blocks/BlockManager.h"
#include "Tool/Tool.h"
#include "Tool/Debugger.h"
#include "Level/World.h"
#include "Resource/ResManager.h"
#include "godot_cpp/classes/progress_bar.hpp"
#include "godot_cpp/classes/scene_tree.hpp"
#include "godot_cpp/classes/thread.hpp"
#include "godot_cpp/classes/tween.hpp"
#include "godot_cpp/core/memory.hpp"
#include "godot_cpp/variant/callable_method_pointer.hpp"
#include "godot_cpp/classes/window.hpp"

using namespace minecraft::GUI;

void GUIInit::_bind_methods(){

}

void GUIInit::_ready(){
    NOT_IN_EDITOR
    Debugger* debugger = memnew(Debugger);
    thread = memnew(godot::Thread);
    thread->start(callable_mp(this , &GUIInit::load));
}

void GUIInit::_physics_process(double _delta){
    NOT_IN_EDITOR
    if(thread.is_valid()){
        if(thread -> is_started() && !thread -> is_alive()){
            thread->wait_to_finish();
            thread = nullptr;
            finish_anima();
        }
    }
}

void GUIInit::finish_anima(){
    godot::Ref<godot::Tween> tween = create_tween();
    godot::ProgressBar* progress_node = get_node<godot::ProgressBar>("List/Progress");
    if(progress_node == nullptr){
        WARN_NODE_NOTFOUNDED;
        jump();
    }
    else{
        tween->set_ease(godot::Tween::EASE_IN_OUT);
        tween -> set_trans(godot::Tween::TRANS_QUAD);
        tween->tween_property(progress_node , "value" , 100.0 , 0.8);
        tween->connect("finished" , callable_mp(this , &GUIInit::jump));
    }
}

void GUIInit::jump(){
    World* world = memnew(World);
    get_tree()->change_scene_to_node(world);
}

void GUIInit::load(){
    ResManager* RSM = memnew(ResManager);
    get_tree() -> get_root() -> call_deferred("add_child" , RSM);
    BlockManager* BM = memnew(BlockManager);
    get_tree() -> get_root() -> call_deferred("add_child" , BM);
    
}