#include "godot_cpp/classes/project_settings.hpp"
#include "godot_cpp/variant/string.hpp"
#include "godot_cpp/variant/variant.hpp"

namespace godot{
    class SettingGetter {
        public:
            template<typename T>
            static T get_setting(godot::String path , T default_value);
    };


template<typename T>
T SettingGetter::get_setting(godot::String path , T default_value){
    ProjectSettings* PS = godot::ProjectSettings::get_singleton();
    godot::Variant raw_setting = PS->get_setting(path , default_value);
    godot::Variant default_setting = godot::Variant(default_value);
    return T((raw_setting.get_type() == default_setting.get_type()) ? raw_setting : default_setting);
}

}