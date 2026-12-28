namespace zurvan {
    template<typename... T>
    void mask_set_components(Mask& mask) {
        (mask.set(get_component_id<std::remove_cvref_t<T>>()), ...);
    }
}