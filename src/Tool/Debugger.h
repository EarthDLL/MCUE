
#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/classes/ref.hpp"
#include "godot_cpp/classes/wrapped.hpp"
#include "godot_cpp/variant/string.hpp"

namespace minecraft {
    class Debugger : public godot::Object{
        GDCLASS(Debugger,godot::Object)
        private:
            inline static Debugger* debugger = nullptr;
            inline static bool use_file = false;
            godot::Ref<godot::FileAccess> file = nullptr;
        public:
            static Debugger* get_singliton();
            static void _bind_methods();
            void print(godot::String arg);
            Debugger();
    };
}
