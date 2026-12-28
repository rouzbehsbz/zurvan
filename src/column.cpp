#include "zurvan/column.hpp"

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
    T* Column<T>::get(std::size_t row) {
        if (row >= data.size()) {
            return nullptr;
        }

        return data.at(row);
    }

    template<typename T>
    void Column<T>::copy(std::size_t source_row, std::size_t target_row, IColumn &target) {
        auto& target_column = dynamic_cast<Column<T>&>(target);
        target_column.data.at(target_row) = std::move(data.at(source_row));
    }

    template<typename T>
    std::span<T> Column<T>::view() {
        return data;
    }
}
