#pragma once

#include <bitset>
#include <memory>
#include <optional>
#include <typeindex>
#include <vector>
#include "entity.hpp"
#include "column.hpp"

namespace zurvan {
    using Mask = std::bitset<256>;

    class Archetype {
    private:
        Mask mask;

        std::vector<Entity> entities;
        std::vector<std::unique_ptr<IColumn>> columns;
        std::unordered_map<std::type_index, std::size_t> component_indexes;

    public:
        std::size_t add_entity(const Entity &entity);
        std::optional<Entity> remove_entity_at_row(std::size_t row);

        template <typename T>
        void add_component(std::size_t row, T component);

        template <typename T>
        std::optional<Column<T>&> get_column();
    };
}
