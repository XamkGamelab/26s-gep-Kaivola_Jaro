#pragma once
#include <vector>
#include <cstddef>
#include <algorithm>
#include <glm/glm.hpp>

#include "../core/game_object.hpp"
#include "sprite.hpp"
#include "../core/resource_manager.hpp"

namespace gep::components
{
    enum class enemy_type
    {
        fast,
        normal,
        tank
    };

    class [[nodiscard]] enemy : public core::component_interface
    {
    public:
        enemy(core::game_object* owner, enemy_type type, const std::vector<glm::vec2>& waypoints, core::resource_manager& resources);

        auto update(float delta_time) -> void override;

        auto take_damage(float damage) -> void;

        auto is_dead() const noexcept -> bool;
        auto has_reached_end() const noexcept -> bool;

        auto get_health() const noexcept -> float;
        auto get_max_health() const noexcept -> float;
        auto get_speed() const noexcept -> float;
        auto get_money() const noexcept -> int;
        auto get_damage() const noexcept -> int;

        auto apply_slow(float duration) noexcept -> void;
        auto is_slowed() const noexcept -> bool;

    private:
        const std::vector<glm::vec2>& waypoints;

        std::size_t next_waypoint{ 1 };

        float max_health{ 100.0f };
        float health{ 100.0f };
        float speed{ 1.5f };

        int money{ 1 };
        int damage{ 1 };

        bool reached_end{ false };

        float slow_timer{ 0.0f };
        float damage_flash_timer{ 0.0f };
    };

    inline enemy::enemy(core::game_object* owner, enemy_type type, const std::vector<glm::vec2>& waypoints, core::resource_manager& resources) : core::component_interface(owner), waypoints(waypoints)
    {
        auto* sprite = owner->add_component<components::sprite>();

        switch (type)
        {
        case enemy_type::fast:
            max_health = 100.0f;
            speed = 3.0f;
            money = 1;
            damage = 1;

            sprite->set_texture(resources.load_texture("assets/fast_enemy.png"));
            sprite->set_size({ 0.6f, 0.6f });
            break;

        case enemy_type::normal:
            max_health = 200.0f;
            speed = 1.5f;
            money = 2;
            damage = 1;

            sprite->set_texture(resources.load_texture("assets/normal_enemy.png"));
            sprite->set_size({ 0.8f, 0.8f });
            break;

        case enemy_type::tank:
            max_health = 300.0f;
            speed = 0.75f;
            money = 3;
            damage = 2;

            sprite->set_texture(resources.load_texture("assets/tank_enemy.png"));
            sprite->set_size({ 0.95f, 0.95f });
            break;
        }

        sprite->set_layer(1);

        health = max_health;

        if (!waypoints.empty())
        {
            const auto spawn = waypoints.front();

            owner->get_transform().set_position({ spawn.x, spawn.y, 0.0f });
        }
    }

    inline auto enemy::update(float delta_time) -> void
    {
        if (is_dead() || reached_end)
            return;

        const float slowed_time = std::min(delta_time, slow_timer);
        const float normal_time = delta_time - slowed_time;
        float movement = speed * 0.5f * slowed_time + speed * normal_time;

        slow_timer = std::max(0.0f, slow_timer - delta_time);
        damage_flash_timer = std::max(0.0f, damage_flash_timer - delta_time);


        auto* sprite =get_owner()->get_component<components::sprite>();

        if (sprite != nullptr)
        {
            if (damage_flash_timer > 0.0f)
            {
                sprite->set_color(
                    { 1.0f, 0.3f, 0.3f, 1.0f });
            }
            else if (is_slowed())
            {
                sprite->set_color(
                    { 0.4f, 0.7f, 1.0f, 1.0f });
            }
            else
            {
                sprite->set_color(
                    { 1.0f, 1.0f, 1.0f, 1.0f });
            }
        }

        auto& transform = get_owner()->get_transform();

        glm::vec2 position{ transform.get_position().x, transform.get_position().y };

        while (movement > 0.0f && next_waypoint < waypoints.size())
        {
            const auto target = waypoints[next_waypoint];
            const auto direction = target - position;
            const float distance = glm::length(direction);

            if (movement >= distance)
            {
                position = target;
                movement -= distance;

                ++next_waypoint;
            }
            else
            {
                position += glm::normalize(direction) * movement;

                movement = 0.0f;
            }
        }

        transform.set_position({ position.x, position.y, 0.0f });

        if (next_waypoint >= waypoints.size())
        {
            reached_end = true;
        }
    }

    inline auto enemy::take_damage(float damage) -> void
    {
        if (is_dead() || reached_end || damage <= 0.0f)
            return;

        health = std::max(0.0f, health - damage);

        damage_flash_timer = 0.12f;
    }

    inline auto enemy::is_dead() const noexcept -> bool
    {
        return health <= 0.0f;
    }

    inline auto enemy::has_reached_end() const noexcept -> bool
    {
        return reached_end;
    }

    inline auto enemy::get_health() const noexcept -> float
    {
        return health;
    }

    inline auto enemy::get_max_health() const noexcept -> float
    {
        return max_health;
    }

    inline auto enemy::get_speed() const noexcept -> float
    {
        return speed;
    }

    inline auto enemy::get_money() const noexcept -> int
    {
        return money;
    }

    inline auto enemy::get_damage() const noexcept -> int
    {
        return damage;
    }

    inline auto enemy::apply_slow(float duration) noexcept -> void
    {
        if (is_dead() || reached_end)
            return;

        slow_timer = std::max(slow_timer, duration);
    }

    inline auto enemy::is_slowed() const noexcept -> bool
    {
        return slow_timer > 0.0f;
    }
}