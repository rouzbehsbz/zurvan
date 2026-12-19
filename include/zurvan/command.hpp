#pragma once

#include <concepts>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>
#include "entity.hpp"

namespace zurvan {
    class World;

    class ICommand {
    public:
        virtual ~ICommand() = default;
        virtual void execute(World& world) = 0;
    };

    template<typename... T>
    class SetComponentsCommand: public ICommand {
    public:
        Entity entity;
        std::tuple<T...> components;

        explicit SetComponentsCommand(const Entity &entity, T... components);
        void execute(World& world) override;
    };

    template<typename... T>
    class DeleteComponentsCommand: public ICommand {
    public:
        Entity entity;

        explicit DeleteComponentsCommand(const Entity &entity);
        void execute(World& world) override;
    };

    class DespawnCommand: public ICommand {
    public:
        Entity entity;

        explicit DespawnCommand(const Entity& entity);
        void execute(World& world) override;
    };

    class Commands {
    private:
        std::vector<std::unique_ptr<ICommand>> pending;
        std::mutex mu;

    public:
        template<typename T> requires std::derived_from<T, ICommand>
        void push(T command);

        void apply(World& world);
    };
}
