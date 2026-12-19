#include "zurvan/world.hpp"

namespace zurvan {
    Entity World::spawn() {
        auto const index = entity_index_counter.fetch_add(1, std::memory_order_relaxed);
        return Entity(index);
    }

    template <typename T> requires std::derived_from<T, IColumn>
    void World::push_command(T& command) {
        commands.push(command);
    }

    template<typename T>
    void World::push_event(T& event) {
        events.push(event);
    }
}
