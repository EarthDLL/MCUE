#include "EntityLocationComponent.h"

using namespace minecraft;

class EntityMovableComponent : public EntityLocationComponent{
    public:
        Vector3 velocity = Vector3();
};