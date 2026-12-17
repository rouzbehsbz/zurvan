#pragma once

#include "entity.hpp"

namespace zurvan {
    class Allocator {
    public:
        template <typename T>
        void add_component(Entity entity, T component);

        template<typename T>
        void delete_component(Entity entity);

        void delete_entity(Entity entity);
    };
}
