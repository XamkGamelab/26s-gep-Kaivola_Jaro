#pragma once
#include "../core/component_interface.hpp"

namespace gep::components
{
    using component = core::component_interface;

    class [[nodiscard]] sprite : public component
    {
    public:
        using component::component;


        auto set_texture(std::shared_ptr<renderer::texture> value) -> void
        {
            sprite_texture = std::move(value);
        }

        auto remove_texture() noexcept -> void
        {
            sprite_texture.reset();
        }

        auto set_color(const glm::vec4& value) noexcept -> void
        {
            color = value;
        }

        auto set_size(const glm::vec2& value) noexcept -> void
        {
            size = value;
        }

        auto set_layer(int value) noexcept -> void
        {
            layer = value;
        }

        auto get_layer() const noexcept -> int
        {
            return layer;
        }


    private:
        std::shared_ptr<renderer::texture> sprite_texture;
        glm::vec4 color{ 1.0f };
        glm::vec2 size{ 1.0f };
        int layer{ 0 };
    };
}