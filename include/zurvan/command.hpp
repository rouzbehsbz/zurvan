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

    template<typename T>
    class SetComponentCommand: public ICommand {
    public:
        Entity entity;
        T component;

        SetComponentCommand(const Entity &entity, T component);
        void execute(World& world) override;
    };

    template<typename T>
    class DeleteComponentCommand: public ICommand {
    public:
        Entity entity;

        explicit DeleteComponentCommand(const Entity &entity);
        void execute(World& world) override;
    };

    class DespawnCommand: public ICommand {
    public:
        Entity entity;

        explicit DespawnCommand(Entity entity);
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
