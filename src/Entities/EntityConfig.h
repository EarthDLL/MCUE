
#include <cstdint>
#include <string>
#include <vector>
namespace minecraft {
    struct EntityComponent;
    struct EntityConfig{
        public:
            uint16_t id = 0;
            std::string type_id = "";
            std::vector<EntityComponent> components;
            
    };
}