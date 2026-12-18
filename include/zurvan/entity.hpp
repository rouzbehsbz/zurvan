#pragma once

#include <cstdint>

namespace zurvan {
    class Entity {
    private:
        std::uint32_t index;

    public:
        explicit Entity(std::uint32_t index);
        Entity(const Entity& other) = default;

        [[nodiscard]] std::uint32_t get_index() const;
    };
}