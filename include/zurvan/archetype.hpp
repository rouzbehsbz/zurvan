#pragma once

#include <bitset>
#include <memory>
#include <optional>
#include <vector>
#include "entity.hpp"
#include "column.hpp"
#include "mask.hpp"

namespace zurvan {
    class Archetype {
    private:
        Mask mask;

        std::vector<Entity> entities;
        std::vector<std::unique_ptr<IColumn>> columns;
        std::unordered_map<std::size_t, std::size_t> component_indexes;

    public:
        [[nodiscard]]
        std::size_t add_entity(const Entity &entity);
        std::optional<Entity> delete_entity(std::size_t row);

        template <typename... T>
        void add_components(std::size_t row, T&&... components);

        void copy_components(std::size_t source_row, std::size_t target_row, Archetype& target);

        template <typename T>
        Column<T>& get_column();

        template <typename T>
        T* get_component(std::size_t row);

        template <typename... T>
        std::tuple<T*...> get_components(std::size_t row);

        template <typename... T, typename F>
        void query(F&& callback);
    };
}
