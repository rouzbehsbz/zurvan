#include "zurvan/archetype.hpp"

#include "zurvan/component.hpp"

namespace zurvan {
    std::size_t Archetype::add_entity(const Entity &entity) {
        const auto row = entities.size();
        entities.push_back(entity);

        for (const auto& column : columns) {
            column->resize(entities.size());
        }

        return row;
    }

    std::optional<Entity> Archetype::remove_entity_at_row(const std::size_t row) {
        std::optional<Entity> swapped_entity;

        if (row >= entities.size() || entities.empty()) {
            return std::nullopt;
        }

        if (const auto last_index = entities.size() - 1; row != last_index) {
            swapped_entity = entities[last_index];
            entities[row] = *swapped_entity;
        }

        entities.pop_back();

        for (const auto& column : columns) {
            column->remove(row);
        }

        return swapped_entity;
    }

    template<typename T>
    void Archetype::add_component(std::size_t row, T component) {
        auto& column = get_column<T>();

        column.set(row, std::move(component));
    }

    template<typename T>
    std::optional<Column<T> &> Archetype::get_column() {
        const auto index = component_indexes.at(get_component_id<T>());
        auto& column = dynamic_cast<Column<T>&>(*columns[index]);

        return column;
    }
}
