#pragma once

#include "entity.hpp"
#include "archetype.hpp"

namespace zurvan {
    class Allocator {
    private:
        struct Location {
            Mask mask;
            std::size_t row;
        };

        std::unordered_map<Mask, std::unique_ptr<Archetype>> archetypes;
        std::unordered_map<Entity, Location> locations;

    public:
        template <typename T>
        void add_component(Entity entity, T component);

        template<typename T>
        void delete_component(Entity entity);

        void delete_entity(Entity entity);
    };
}
