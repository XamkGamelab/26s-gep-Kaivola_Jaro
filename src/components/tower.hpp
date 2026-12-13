#pragma once
#include <vector>
#include <algorithm>
#include <glm/glm.hpp>

#include "../core/game_object.hpp"
#include "../core/resource_manager.hpp"

#include "sprite.hpp"
#include "enemy.hpp"

namespace gep::components
{
    enum class tower_type
    {
        quick,
        slow,
        heavy
    };

    class [[nodiscard]] tower : public core::component_interface
    {
    public:
        tower(core::game_object* owner, tower_type type, const std::vector<core::game_object*>& enemies, core::resource_manager& resources);

        auto update(float delta_time) -> void override;

        auto get_damage() const noexcept -> float;
        auto get_range() const noexcept -> float;
        auto get_cooldown() const noexcept -> float;
        auto get_cost() const noexcept -> int;

        static auto get_cost(tower_type type) noexcept -> int;
        static auto get_range(tower_type type) noexcept -> float;

        auto is_attacking() const noexcept -> bool;

        auto get_attack_position() const noexcept -> glm::vec2;
        auto get_attack_color() const noexcept -> glm::vec4;

    private:
        const std::vector<core::game_object*>& enemies;

        float damage{ 10.0f };
        float range{ 1.8f };
        float cooldown{ 0.25f };

        int cost{ 5 };

        float attack_timer{ 0.0f };
        float attack_effect_timer{ 0.0f };

        float slow_duration{ 0.0f };

        glm::vec2 attack_position{ 0.0f };

        glm::vec4 attack_color{ 1.0f, 0.9f, 0.3f, 1.0f };
    };

    inline tower::tower(core::game_object* owner, tower_type type, const std::vector<core::game_object*>& enemies, core::resource_manager& resources) : core::component_interface(owner), enemies(enemies)
    {
        auto* sprite = owner->add_component<components::sprite>();

        cost = get_cost(type);
        range = get_range(type);

        switch (type)
        {
        case tower_type::quick:
            damage = 10.0f;
            cooldown = 0.25f;

            attack_color = { 1.0f, 0.9f, 0.3f, 1.0f };

            sprite->set_texture(resources.load_texture("assets/quick_tower.png"));

            break;

        case tower_type::slow:
            damage = 15.0f;
            cooldown = 1.0f;

            slow_duration = 2.0f;
            attack_color = { 0.3f, 0.8f, 1.0f, 1.0f };

            sprite->set_texture(resources.load_texture("assets/slow_tower.png"));

            break;

        case tower_type::heavy:
            damage = 100.0f;
            cooldown = 3.0f;

            attack_color = { 1.0f, 0.4f, 0.2f, 1.0f };

            sprite->set_texture(resources.load_texture("assets/sniper_tower.png"));

            break;
        }

        sprite->set_size({ 0.8f, 0.8f });
        sprite->set_layer(2);
    }

    inline auto tower::update(float delta_time) -> void
    {
        attack_timer -= delta_time;

        attack_effect_timer = std::max(0.0f, attack_effect_timer - delta_time);

        if (attack_timer > 0.0f)
            return;

        const glm::vec2 position{ get_owner()->get_transform().get_position() };

        enemy* target = nullptr;

        float closest_distance = range;

        for (auto* object : enemies)
        {
            auto* enemy_component =
                object->get_component<components::enemy>();

            if (enemy_component == nullptr || enemy_component->is_dead() || enemy_component->has_reached_end())
            {
                continue;
            }

            const glm::vec2 enemy_position{ object->get_transform().get_position() };

            const float distance = glm::length(enemy_position - position);

            if (distance <= closest_distance)
            {
                closest_distance = distance;
                target = enemy_component;
            }
        }

        if (target == nullptr)
        {
            attack_timer = 0.0f;
            return;
        }

        attack_position = glm::vec2{ target->get_owner() -> get_transform().get_position() };

        target->take_damage(damage);

        if (slow_duration > 0.0f)
        {
            target->apply_slow(slow_duration);
        }

        attack_timer += cooldown;

        attack_effect_timer = 0.1f;
    }

    inline auto tower::get_damage() const noexcept -> float
    {
        return damage;
    }

    inline auto tower::get_range() const noexcept -> float
    {
        return range;
    }

    inline auto tower::get_cooldown() const noexcept -> float
    {
        return cooldown;
    }

    inline auto tower::get_cost() const noexcept -> int
    {
        return cost;
    }

    inline auto tower::is_attacking() const noexcept -> bool
    {
        return attack_effect_timer > 0.0f;
    }

    inline auto tower::get_attack_position() const noexcept -> glm::vec2
    {
        return attack_position;
    }

    inline auto tower::get_attack_color() const noexcept -> glm::vec4
    {
        return attack_color;
    }

    // used when the tower is not yet placed

    inline auto tower::get_cost(tower_type type) noexcept -> int
    {
        switch (type)
        {
        case tower_type::quick:
            return 5;

        case tower_type::slow:
            return 10;

        case tower_type::heavy:
            return 15;
        }

        return 0;
    }

    inline auto tower::get_range(tower_type type) noexcept -> float
    {
        switch (type)
        {
        case tower_type::quick:
            return 1.8f;

        case tower_type::slow:
            return 3.0f;

        case tower_type::heavy:
            return 6.0f;
        }

        return 0.0f;
    }

}