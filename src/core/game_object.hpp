#pragma once
#include <memory>
#include <vector>
#include <utility>
#include "component_interface.hpp"
#include "transform.hpp"

namespace gep::core
{
    class [[nodiscard]] game_object
    {
    public:
        game_object() = default;
        game_object(const game_object&) = delete;
        game_object(game_object&&) = delete;
        game_object& operator=(const game_object&) = delete;
        game_object& operator=(game_object&&) = delete;

        template <component_type T, typename... Args>
        auto add_component(Args&&... args) -> T*;

        template <component_type T>
        auto get_component() -> T*;

        auto get_transform() noexcept -> transform&
        {
            return object_transform;
        }

        auto get_transform() const noexcept -> const transform&
        {
            return object_transform;
        }

        auto update(float delta_time) -> void;

    private:
        transform object_transform{};
        std::vector<std::unique_ptr<component_interface>> components;
    };

    template <component_type T, typename... Args>
    inline auto game_object::add_component(Args&&... args) -> T*
    {
        auto component = std::make_unique<T>(this, std::forward<Args>(args)...);
        auto* component_ptr = component.get();
        components.push_back(std::move(component));
        return component_ptr;
    }

    template <component_type T>
    inline auto game_object::get_component() -> T*
    {
        for (auto& component : components)
        {
            if (auto* result = dynamic_cast<T*>(component.get()))
                return result;
        }
        return nullptr;
    }

    inline auto game_object::update(float delta_time) -> void
    {
        for (auto& component : components)
            component->update(delta_time);
    }
}