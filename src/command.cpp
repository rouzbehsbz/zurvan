#include "zurvan/command.hpp"

#include "zurvan/world.hpp"

namespace zurvan {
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
