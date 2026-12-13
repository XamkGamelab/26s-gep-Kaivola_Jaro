#pragma once
#include <array>
#include <memory>
#include <string>
#include <optional>
#include <algorithm>
#include <glm/glm.hpp>

#include "resource_manager.hpp"
#include "transform.hpp"

#include "../renderer/renderer2D.hpp"
#include "../renderer/camera.hpp"
#include "../components/tower.hpp"

namespace gep::core
{
    class [[nodiscard]] ui
    {
    public: ui(resource_manager& resources, float width, float height);

        auto resize(float width, float height) -> void;
        auto render(const renderer::renderer_2d& renderer, int lives, int money, int wave, components::tower_type selected_tower) const -> void;
        auto render_game_over(const renderer::renderer_2d& renderer, bool victory) const -> void;
        auto get_clicked_tower(float mouse_x, float mouse_y) const -> std::optional<components::tower_type>;
        auto is_mouse_over_ui(float mouse_x, float mouse_y) const -> bool;

    private:
        renderer::camera ui_camera;

        float width;
        float height;

        float half_width;

        static constexpr float half_height = 5.0f;

        std::shared_ptr<renderer::texture> heart;
        std::shared_ptr<renderer::texture> coin;

        std::shared_ptr<renderer::texture> victory_sprite;
        std::shared_ptr<renderer::texture> defeat_sprite;
        std::shared_ptr<renderer::texture> restart_sprite;

        std::array<std::shared_ptr<renderer::texture>, 10> numbers;

        std::array<std::shared_ptr<renderer::texture>, 3> waves;

        std::array<std::shared_ptr<renderer::texture>, 3> tower_icons;

        std::array<components::tower_type, 3> tower_types
        {
            components::tower_type::quick,
            components::tower_type::slow,
            components::tower_type::heavy
        };

        auto draw_sprite(const renderer::renderer_2d& renderer, const renderer::texture* texture, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color = glm::vec4{ 1.0f }) const -> void;
        auto draw_number(const renderer::renderer_2d& renderer, int number, const glm::vec2& position, float size, const glm::vec4& color = glm::vec4{ 1.0f }) const -> void;

        auto get_mouse_position(float mouse_x, float mouse_y) const -> glm::vec2;
        auto get_button_position(int index) const -> glm::vec2;
    };

    inline ui::ui(resource_manager& resources, float width, float height) : ui_camera(width, height, half_height), width(width), height(height), half_width(half_height* width / height)
    {
        heart = resources.load_texture("assets/ui/heart.png");
        coin = resources.load_texture("assets/ui/coin.png");
        victory_sprite = resources.load_texture("assets/ui/victory.png");
        defeat_sprite = resources.load_texture("assets/ui/defeat.png");
        restart_sprite = resources.load_texture("assets/ui/retry.png");


        for (int i = 0; i < 10; ++i)
        {
            numbers[i] = resources.load_texture("assets/ui/" + std::to_string(i) + ".png");
        }

        for (int i = 0; i < 3; ++i)
        {
            waves[i] = resources.load_texture("assets/ui/wave" + std::to_string(i + 1) + ".png");
        }


        tower_icons[0] = resources.load_texture("assets/rapid_tower.png");
        tower_icons[1] = resources.load_texture("assets/frost_tower.png");
        tower_icons[2] = resources.load_texture("assets/sniper_tower.png");
    }

    inline auto ui::resize(float width, float height) -> void
    {
        if (width <= 0.0f || height <= 0.0f)
            return;

        this->width = width;
        this->height = height;

        half_width = half_height * width / height;

        ui_camera.resize(width, height);
    }

    inline auto ui::draw_sprite(const renderer::renderer_2d& renderer, const renderer::texture* texture, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color) const -> void
    {
        core::transform transform{};

        transform.set_position({ position.x, position.y, 0.0f });
        transform.set_scale({ size.x, size.y, 1.0f });

        renderer.draw_quad(transform, texture, ui_camera, color);
    }

    inline auto ui::draw_number(const renderer::renderer_2d& renderer, int number, const glm::vec2& position, float size, const glm::vec4& color) const -> void
    {
        const std::string digits = std::to_string(std::max(0, number));

        float x = position.x;

        for (char digit : digits)
        {
            const int index = digit - '0';
            draw_sprite(renderer, numbers[index].get(), { x, position.y }, { size * 0.65f, size }, color);

            x += size * 0.7f;
        }
    }

    inline auto ui::get_button_position(int index) const -> glm::vec2
    {
        return
        {
            (index - 1) * 2.6f,
            -4.25f
        };
    }

    inline auto ui::render(const renderer::renderer_2d& renderer, int lives, int money, int wave, components::tower_type selected_tower) const -> void
    {
        const glm::vec4 background{ 0.1f, 0.1f, 0.1f, 0.85f };

        draw_sprite(renderer, nullptr, { -half_width + 1.0f, 4.35f }, { 1.8f, 1.0f }, background);
        draw_sprite(renderer, heart.get(), { -half_width + 0.55f, 4.35f }, { 0.65f, 0.65f });
        draw_number(renderer, lives, { -half_width + 1.25f, 4.35f }, 0.65f);
        draw_sprite(renderer, nullptr, { -half_width + 3.25f, 4.35f }, { 2.5f, 1.0f }, background);
        draw_sprite(renderer, coin.get(), { -half_width + 2.45f, 4.35f }, { 0.65f, 0.65f });
        draw_number(renderer, money, { -half_width + 3.15f, 4.35f }, 0.65f);

        const int wave_index = std::clamp(wave - 1, 0, 2);
        draw_sprite(renderer, waves[wave_index].get(),{ half_width - 1.0f, 4.35f }, { 1.8f, 1.0f });

        for (int i = 0; i < 3; ++i)
        {
            const auto position = get_button_position(i);
            const auto type = tower_types[i];
            const int cost = components::tower::get_cost(type);
            const bool selected = selected_tower == type;
            const bool affordable = money >= cost;


            if (selected)
            {
                draw_sprite(renderer, nullptr, position, { 2.5f, 1.25f }, { 1.0f, 0.8f, 0.2f, 1.0f });
            }

            draw_sprite(renderer, nullptr, position, { 2.35f, 1.1f }, background);

            glm::vec4 color{ 1.0f };

            if (!affordable)
            {
                color = {
                    0.4f, 0.4f, 0.4f, 1.0f
                };
            }

            draw_sprite(renderer, tower_icons[i].get(), { position.x - 0.7f, position.y }, { 0.85f, 0.85f }, color);
            draw_sprite(renderer, coin.get(), { position.x, position.y }, { 0.3f, 0.3f }, color);
            draw_number(renderer, cost, { position.x + 0.4f, position.y }, 0.5f, color);
        }
    }

    inline auto ui::get_mouse_position(float mouse_x, float mouse_y) const -> glm::vec2
    {
        return
        {
            (2.0f * mouse_x / width - 1.0f)* half_width, (1.0f - 2.0f * mouse_y / height)* half_height
        };
    }

    inline auto ui::get_clicked_tower( float mouse_x, float mouse_y) const -> std::optional<components::tower_type>
    {
        const auto mouse = get_mouse_position(mouse_x, mouse_y);

        for (int i = 0; i < 3; ++i)
        {
            const auto position = get_button_position(i);

            const auto difference = glm::abs(mouse - position);

            if (difference.x <= 1.25f && difference.y <= 0.625f)
            {
                return tower_types[i];
            }
        }

        return std::nullopt;
    }

    inline auto ui::is_mouse_over_ui(float mouse_x, float mouse_y) const -> bool
    {
        const auto mouse = get_mouse_position(mouse_x, mouse_y);

        if (mouse.y >= 3.75f || mouse.y <= -3.5f)
        {
            return true;
        }

        return false;
    }

    inline auto ui::render_game_over( const renderer::renderer_2d& renderer, bool victory) const -> void
    {
        draw_sprite(renderer, nullptr, { 0.0f, 0.0f }, { half_width * 2.0f, half_height * 2.0f }, { 0.0f, 0.0f, 0.0f, 0.7f });
        const auto* texture = victory ? victory_sprite.get() : defeat_sprite.get();

        draw_sprite(renderer, texture, { 0.0f, 0.8f }, { 6.0f, 2.5f });
        draw_sprite( renderer, restart_sprite.get(), { 0.0f, -1.5f }, { 2.5f, 1.0f });
    }
}