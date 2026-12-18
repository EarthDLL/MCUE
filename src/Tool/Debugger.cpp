#include "Debugger.h"
#include "SettingGetter.h"
#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/utility_functions.hpp"

using namespace minecraft;

Debugger* Debugger::get_singliton(){
    return debugger;
}

void Debugger::_bind_methods(){

}

Debugger::Debugger(){
    debugger = this;
    use_file = godot::SettingGetter::get_setting<bool>("minecraft/debugger/use_log_file" , use_file);
}

void Debugger::print(godot::String arg){
    godot::UtilityFunctions::print(arg);

    if(use_file){
        if(file.is_null()){file = godot::FileAccess::open("user://log.log",godot::FileAccess::WRITE);}
        if(file.is_valid()){
            file->store_line(arg);
            file->flush();
        }
    }
}