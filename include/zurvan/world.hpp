#pragma once

#include <atomic>
#include <cstdint>

#include "allocator.hpp"
#include "archetype.hpp"
#include "command.hpp"
#include "entity.hpp"

namespace zurvan {
    class World {
    private:
        std::atomic<std::uint32_t> entity_index_counter;
        Allocator allocator;
        Commands commands;

    public:
        Entity spawn();

        template <typename T> requires std::derived_from<T, IColumn>
        void push_command(T command);
    };
}
