#pragma once

#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/object_id.hpp"
#include "godot_cpp/variant/string.hpp"
#include <string>

namespace std {
    template<>
    struct hash<godot::Vector2i> {
        size_t operator()(const godot::Vector2i& v) const {
            size_t h1 = std::hash<float>()(v.x);
            size_t h2 = std::hash<float>()(v.y);
            return h1 ^ (h2 << 1);
        }
    };
};

#define WARN(mess) godot::UtilityFunctions::push_warning(mess);

inline std::string str(godot::String Str){
    
    return Str.utf8().get_data();
}

template<typename T>
struct ObjRef{
private:
    T* obj = nullptr;
    godot::ObjectID obj_id;
public:
    bool is_instance_valid();
    T* get_object();
    ObjRef(T* v);
    ObjRef();
};

template<typename T>
bool ObjRef<T>::is_instance_valid(){
    return godot::ObjectDB::get_instance(obj_id) != nullptr;
};
template<typename T>
T* ObjRef<T>::get_object(){
    return is_instance_valid() ? obj : nullptr;
};
template<typename T>
ObjRef<T>::ObjRef(T* v){
    if(v == nullptr){return;}
    obj = v;
    obj_id = obj -> get_instance_id();
};
template<typename T>
ObjRef<T>::ObjRef(){

}