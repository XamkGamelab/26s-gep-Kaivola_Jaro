#pragma once
#include <memory>
#include <utility>
#include "../core/game_object.hpp"
#include "../renderer/renderer2D.hpp"

namespace gep::components
{
    class sprite : public core::component_interface
    {
    public:
        using core::component_interface::component_interface;

        auto set_texture(std::shared_ptr<renderer::texture> texture) -> void
        {
            sprite_texture = std::move(texture);
        }

        auto remove_texture() -> void
        {
            sprite_texture.reset();
        }

        auto set_color(glm::vec4 value) -> void
        {
            color = value;
        }

        auto set_size(glm::vec2 value) -> void
        {
            size = value;
        }

        auto set_layer(int value) -> void
        {
            layer = value;
        }

        auto get_layer() const -> int
        {
            return layer;
        }

        auto render(const renderer::renderer_2d& renderer, const renderer::camera& camera) const -> void
        {
            auto transform = get_owner()->get_transform();
            transform.set_scale(transform.get_scale() * glm::vec3{ size.x, size.y, 1.0f });
            renderer.draw_quad(transform, sprite_texture.get(), camera, color);
        }

    private:
        std::shared_ptr<renderer::texture> sprite_texture;
        glm::vec4 color{ 1.0f };
        glm::vec2 size{ 1.0f };
        int layer{ 0 };
    };
}