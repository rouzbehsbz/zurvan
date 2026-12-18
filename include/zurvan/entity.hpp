#pragma once

#include <cstdint>
#include <functional>

namespace zurvan {
    class Entity {
    private:
        std::uint32_t index;

    public:
        explicit Entity(std::uint32_t index);
        bool operator==(const Entity &other) const = default;

        Entity(const Entity& other) = default;
        [[nodiscard]] std::uint32_t get_index() const;
    };
}

template <>
struct std::hash<zurvan::Entity> {
    std::size_t operator()(const zurvan::Entity& entity) const noexcept {
        return std::hash<std::uint32_t>{}(entity.get_index());
    }
};