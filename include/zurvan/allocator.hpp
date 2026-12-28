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
        Archetype& get_archetype(const Mask& mask);

        template <typename... T>
        void add_components(Entity entity, T&&... components);

        template<typename... T>
        void delete_components(Entity entity);

        void delete_entity(Entity entity);

        template<typename... T>
        [[nodiscard]]
        std::tuple<T*...> get_components(Entity entity);

        template <typename... T, typename F>
        void query(F&& callback);
    };
}
