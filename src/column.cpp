#include "zurvan/column.hpp"

#include <optional>

namespace zurvan {
    template<typename T>
    void Column<T>::set(std::size_t row, T value) {
        data.at(row) = std::move(value);
    }

    template<typename T>
    void Column<T>::resize(std::size_t size) {
        data.resize(size);
    }

    template<typename T>
    void Column<T>::remove(std::size_t row) {
        if (row >= data.size()) {
            return;
        }

        if (row != data.size() - 1) {
            data.at(row) = std::move(data.back());
        }

        data.pop_back();
    }

    template<typename T>
    std::optional<T &> Column<T>::get(std::size_t row) {
        if (row >= data.size()) {
            return std::nullopt;
        }

        return data.at(row);
    }
}
