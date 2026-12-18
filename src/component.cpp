#include "zurvan/component.hpp"

#include <cstddef>

namespace zurvan {
    template<typename T>
    std::size_t get_component_id() {
        static const std::size_t component_id = component_id_counter.fetch_add(1, std::memory_order_relaxed);
        return component_id;
    }
}
