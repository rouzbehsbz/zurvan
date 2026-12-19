#include "zurvan/command.hpp"

#include "zurvan/world.hpp"

namespace zurvan {
    template<typename... T>
    SetComponentsCommand<T...>::SetComponentsCommand(const Entity &entity, T... components): entity(entity), components(std::move(components)...) {}

    template<typename... T>
    void SetComponentsCommand<T...>::execute(World& world) {
        auto add = [&](auto&... values) {
            world.allocator.add_components(entity, values...);
        };

        std::apply(add, components);
    }

    template<typename... T>
    DeleteComponentsCommand<T...>::DeleteComponentsCommand(const Entity &entity): entity(entity) {}

    template<typename... T>
    void DeleteComponentsCommand<T...>::execute(World& world) {
        world.allocator.delete_components<T...>(entity);
    }

    DespawnCommand::DespawnCommand(const Entity& entity): entity(entity) {}

    void DespawnCommand::execute(World& world) {
        world.allocator.delete_entity(entity);
    }

    template<typename T> requires std::derived_from<T, ICommand>
    void Commands::push(T command) {
        auto ptr = std::make_unique<T>(std::move(command));

        std::lock_guard<std::mutex> lock(mu);
        pending.push_back(std::move(ptr));
    }

    void Commands::apply(World &world) {
        std::lock_guard<std::mutex> lock(mu);

        for (const auto& command : pending) {
            command->execute(world);
        }

        pending.clear();
    }
}
