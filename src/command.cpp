#include "zurvan/command.hpp"

#include "zurvan/world.hpp"

namespace zurvan {
    template<typename T>
    SetComponentCommand<T>::SetComponentCommand(const Entity &entity, T component): entity(entity), component(component) {}

    template<typename T>
    void SetComponentCommand<T>::execute(World &world) {
        world.allocator.add_component(entity, component);
    }

    template<typename T>
    DeleteComponentCommand<T>::DeleteComponentCommand(const Entity &entity): entity(entity) {};

    template<typename T>
    void DeleteComponentCommand<T>::execute(World &world) {
        world.allocator.delete_component<T>(entity);
    }

    DespawnCommand::DespawnCommand(const Entity &entity): entity(entity) {}

    void DespawnCommand::execute(World &world) {
        world.allocator.delete_entity(entity);
    }

    template<Command T>
    void Commands::push(T command) {
        const Action action = [=](World& world) {
            command.execute(world);
        };

        std::lock_guard<std::mutex> lock(mu);
        pending.push_back(action);
    }

    void Commands::apply(World &world) {
        std::lock_guard<std::mutex> lock(mu);

        for (auto& action : pending) {
            action(world);
        }

        pending.clear();
    }
}
