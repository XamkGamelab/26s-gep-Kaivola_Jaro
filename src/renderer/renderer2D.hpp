#pragma once
#include "shader.hpp"
#include "texture.hpp"
#include <cstdint>
#include <memory>
#include <glm/glm.hpp>

namespace gep::core
{
    class transform;
    class resource_manager;
}

namespace gep::renderer
{
    class camera;

    class [[nodiscard]] renderer_2d
    {
    public:
        renderer_2d(core::resource_manager& resources);
        ~renderer_2d();

        auto clear() const noexcept -> void;
        auto draw_quad(const core::transform& transform, const texture& tex,
            const camera& camera) const -> void;
        auto draw_quad(const core::transform& transform, const texture* tex,
            const camera& camera, const glm::vec4& color) const -> void;

        renderer_2d(const renderer_2d&) = delete;
        renderer_2d(renderer_2d&&) = delete;
        renderer_2d& operator=(const renderer_2d&) = delete;
        renderer_2d& operator=(renderer_2d&&) = delete;

    private:
        uint32_t vao{ 0 }, vbo{ 0 }, ebo{ 0 };
        std::shared_ptr<shader> shader_program;
        texture white_texture;

        auto init_quad() -> void;
    };
}
