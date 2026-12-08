#include "godot_cpp/core/object.hpp"
#include "Tool.h"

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