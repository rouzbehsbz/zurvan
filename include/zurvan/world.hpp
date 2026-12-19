#pragma once

#include <atomic>
#include <cstdint>

#include "allocator.hpp"
#include "command.hpp"
#include "entity.hpp"
#include "event.hpp"

namespace zurvan {
    class World {
    private:
        std::atomic<std::uint32_t> entity_index_counter;
        Allocator allocator;
        Commands commands;
        Events events;

        template <typename... T>
        friend class SetComponentsCommand;

        template<typename... T>
        friend class DeleteComponentsCommand;

        friend class DespawnCommand;

    public:
        Entity spawn();

        template <typename T> requires std::derived_from<T, IColumn>
        void push_command(T& command);

        template <typename T>
        void push_event(T& event);
    };
}
