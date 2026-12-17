#include "zurvan/entity.hpp"

namespace zurvan {
    Entity::Entity(const std::uint32_t index): index(index) {}
    Entity::Entity(const Entity& other): index(other.index) {}

    std::uint32_t Entity::get_index() const {
        return index;
    }
}
