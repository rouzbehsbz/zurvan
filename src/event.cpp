#include "zurvan/event.hpp"

#include <cstddef>
#include <ranges>

namespace zurvan {
    template<typename T>
    std::size_t get_event_id() {
        static const std::size_t event_id = event_id_counter.fetch_add(1, std::memory_order_relaxed);
        return event_id;
    }

    template<typename T>
    void Events::push(T &event) {
        auto event_id = get_event_id<T>();

        std::lock_guard<std::mutex> lock(mu);
        auto [it, inserted] = pending.try_emplace(event_id);

        if (inserted) {
            it->second = std::make_unique<Column<T>>();
        }

        auto& column = dynamic_cast<Column<T>&>(*it->second);
        column.push(std::move(event));
    }

    template<typename T, typename F>
    void Events::on_event(F&& callback) {
        const auto event_id = get_event_id<T>();
        const auto it = current.find(event_id);

        if (it == current.end()) {
            return;
        }

        for (const auto& column = dynamic_cast<const Column<T>&>(*it->second); const auto& event : column.values()) {
            callback(event);
        }
    }

    void Events::apply() {
        std::lock_guard lock(mu);

        current.swap(pending);

        for (const auto &column: pending | std::views::values) {
            column->resize(0);
        }
    }
}
