#pragma once
#include <concepts>

namespace gep::core
{
    class game_object;

    class component_interface
    {
    public:
        component_interface(game_object* owner) : owner(owner)
        {
        
        }

        virtual ~component_interface() = default;

        auto get_owner() const noexcept -> game_object*
        {
            return owner;
        }

        virtual auto update(float delta_time) -> void
        {
        
        }

    private:
        game_object* owner;
    };

    template <typename T>
    concept component_type = std::derived_from<T, component_interface>;
}