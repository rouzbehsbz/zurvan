#pragma once

#include <concepts>
#include <functional>
#include <mutex>
#include <vector>
#include "entity.hpp"

namespace zurvan {
    class World;

    template<typename T>
    class SetComponentCommand {
    public:
        Entity entity;
        T component;

        SetComponentCommand(const Entity &entity, T component);
        void execute(World& world);
    };

    template<typename T>
    class DeleteComponentCommand {
    public:
        Entity entity;

        DeleteComponentCommand(const Entity &entity);
        void execute(World& world);
    };

    class DespawnCommand {
    public:
        Entity entity;

        explicit DespawnCommand(Entity entity);
        void execute(World& world);
    };

    template <typename T>
    concept Command = requires(T& c, World& world) {
        { c.execute(world) } -> std::same_as<void>;
    };

    class Commands {
    private:
        using Action = std::function<void(World&)>;

        std::vector<Action> pending;
        std::mutex mu;

    public:
        template<Command T>
        void push(T command);

        void apply(World& world);
    };
}
