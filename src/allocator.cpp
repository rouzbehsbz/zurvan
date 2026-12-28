#include "zurvan/allocator.hpp"

namespace zurvan {
    Archetype& Allocator::get_archetype(const Mask& mask) {
        auto [it, inserted] = archetypes.try_emplace(mask);
        if (inserted) {
            it->second = std::make_unique<Archetype>();
        }

        return *it->second;
    }

    template<typename... T>
    void Allocator::add_components(const Entity entity, T&&... components) {
        Mask mask;
        mask_set_components<T...>(mask);

        const auto it = locations.find(entity);

        if (it == locations.end()) {
            auto& target = get_archetype(mask);
            const auto row = target.add_entity(entity);

            target.add_components(row, components...);
            locations.emplace(entity, Location{mask, row});

            return;
        }

        auto& [source_mask, source_row] = it->second;
        auto& source = *archetypes.at(source_mask);

        if ((source_mask & mask) == mask) {
            source.add_components(source_row, components...);
            return;
        }

        const auto new_mask = source_mask | mask;
        auto& target = get_archetype(new_mask);
        const auto new_row = target.add_entity(entity);

        source.copy_components(source_row, new_row, target);
        target.add_components(new_row, components...);

        if (const auto swapped = source.delete_entity(source_row)) {
            locations.at(*swapped).row = source_row;
        }

        it->second = Location{new_mask, new_row};
    }

    template<typename... T>
    void Allocator::delete_components(const Entity entity) {
        const auto it = locations.find(entity);

        if (it == locations.end()) {
            return;
        }

        auto& [source_mask, source_row] = it->second;

        Mask mask;
        mask_set_components<T...>(mask);

        const auto new_mask = source_mask & ~mask;
        if (new_mask == source_mask) {
            return;
        }

        auto& source = get_archetype(source_mask);
        auto& target = get_archetype(new_mask);
        const auto new_row = target.add_entity(entity);

        source.copy_components(source_row, new_row, target);

        if (const auto swapped = source.delete_entity(source_row)) {
            locations.at(*swapped).row = source_row;
        }

        it->second = Location{new_mask, new_row};
    }

    void Allocator::delete_entity(const Entity entity) {
        const auto it = locations.find(entity);

        if (it == locations.end()) {
            return;
        }

        const auto& [mask, row] = it->second;
        auto& archetype = get_archetype(mask);

        if (const auto swapped = archetype.delete_entity(row)) {
            locations.at(*swapped).row = row;
        }

        locations.erase(it);
    }

    template<typename... T>
    std::tuple<T *...> Allocator::get_components(const Entity entity) {
        const auto it = locations.find(entity);

        if (it == locations.end()) {
            return {};
        }

        const auto& [mask, row] = it->second;
        auto& archetype = get_archetype(mask);

        return archetype.get_components<T...>(row);
    }

    template<typename... T, typename F>
    void Allocator::query(F &&callback) {
        Mask query_mask;
        mask_set_components<T...>(query_mask);

        for (const auto& [mask, archetype] : archetypes) {
            if ((mask & query_mask) == query_mask) {
                archetype->query<T...>(callback);
            }
        }
    }
}
