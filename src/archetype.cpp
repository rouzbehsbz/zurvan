#include "zurvan/archetype.hpp"

#include <span>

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

    std::optional<Entity> Archetype::delete_entity(const std::size_t row) {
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

    template<typename... T>
    void Archetype::add_components(std::size_t row, T&&... components) {
        (get_column<T>().set(row, std::move(components)), ...);
    }

    void Archetype::copy_components(const std::size_t source_row, const std::size_t target_row, Archetype &target) {
        for (const auto& [id, index] : component_indexes) {
            auto it = target.component_indexes.find(id);
            if (it == target.component_indexes.end()) {
                continue;
            }

            columns[index]->copy(source_row,target_row,*target.columns[it->second]);
        }
    }

    template<typename T>
    Column<T>& Archetype::get_column() {
        const auto index = component_indexes.at(get_component_id<T>());
        auto& column = dynamic_cast<Column<T>&>(*columns[index]);

        return column;
    }

    template<typename T>
    T *Archetype::get_component(std::size_t row) {
        const auto it = component_indexes.find(get_components<T>());
        if (it == component_indexes.end()) {
            return nullptr;
        }

        auto& column = dynamic_cast<Column<T>>(*columns[it->second]);

        return column.get(row);
    }

    template<typename... T>
    std::tuple<T *...> Archetype::get_components(const std::size_t row) {
        return {
            get_component<T>()...
        };
    }

    template<typename... T, typename F>
    void Archetype::query(F &&callback) {
        if (entities.empty()) {
            return;
        }

        callback(std::span<const Entity>{entities}, get_column<T>().view()...);
    }
}
