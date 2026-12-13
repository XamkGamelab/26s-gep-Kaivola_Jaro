#pragma once
#include <vector>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include "scene.hpp"
#include "resource_manager.hpp"

namespace gep::core
{
    class [[nodiscard]] level
    {
    public:
        level(scene& scene, resource_manager& resources);

        auto get_waypoints() const noexcept -> const std::vector<glm::vec2>&;
        auto get_spawn_point() const noexcept -> glm::vec2;
        auto get_end_point() const noexcept -> glm::vec2;

        auto can_place_tower(const glm::vec2& position, float tower_size = 0.8f) const -> bool;

    private:

        std::vector<glm::vec2> waypoints
        {
            { -7.5f,  2.0f },
            { -3.5f,  2.0f },
            { -3.5f, -2.5f },
            {  0.5f, -2.5f },
            {  0.5f,  3.0f },
            {  4.5f,  3.0f },
            {  4.5f, -1.0f },
            {  7.5f, -1.0f }
        };

        float road_width{ 1.0f };
        float level_width{ 16.0f };
        float level_height{ 9.0f };

        auto create_rectangle(scene& scene, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int layer, float rotation = 0.0f) -> void;
    };

    inline level::level(scene& scene, resource_manager& resources)
    {
        //Create path

        for (std::size_t i = 1; i < waypoints.size(); ++i)
        {
            const auto start = waypoints[i - 1];
            const auto end = waypoints[i];

            const auto direction = end - start;
            const auto position = (start + end) * 0.5f;

            const float length = glm::length(direction);
            const float rotation = std::atan2(direction.y, direction.x);

            create_rectangle(scene, position, { length, road_width }, { 0.65f, 0.55f, 0.39f, 1.0f }, -2, rotation);
        }

        // create spawn

        auto* spawn = scene.add_game_object();
        const auto spawn_position = get_spawn_point();

        spawn->get_transform().set_position({ spawn_position.x, spawn_position.y, 0.0f });
        auto* spawn_sprite = spawn->add_component<components::sprite>();
        spawn_sprite->set_texture(resources.load_texture("assets/portal.png"));

        spawn_sprite->set_size({ 2.0f, 2.0f });
        spawn_sprite->set_layer(-1);

        // create end

        auto* base = scene.add_game_object();
        const auto base_position = get_end_point();

        base->get_transform().set_position({ base_position.x, base_position.y, 0.0f });
        auto* base_sprite = base->add_component<components::sprite>();
        base_sprite->set_texture(resources.load_texture("assets/base.png"));

        base_sprite->set_size({ 2.0f, 2.0f });
        base_sprite->set_layer(-1);
        
    }

    inline auto level::create_rectangle(scene& scene, const glm::vec2& position, const glm::vec2& size, const glm::vec4& color, int layer, float rotation) -> void
    {
        auto* object = scene.add_game_object();
        auto& transform = object->get_transform();

        transform.set_position({ position.x, position.y, 0.0f });
        transform.set_rotation(glm::angleAxis(rotation, glm::vec3{ 0.0f, 0.0f, 1.0f }));

        auto* sprite = object->add_component<components::sprite>();

        sprite->set_size(size);
        sprite->set_color(color);
        sprite->set_layer(layer);
    }

    inline auto level::get_waypoints() const noexcept -> const std::vector<glm::vec2>&
    {
        return waypoints;
    }

    inline auto level::get_spawn_point() const noexcept -> glm::vec2
    {
        return waypoints.front();
    }

    inline auto level::get_end_point() const noexcept -> glm::vec2
    {
        return waypoints.back();
    }

    inline auto level::can_place_tower(const glm::vec2& position, float tower_size) const -> bool
    {
        const float half_size = tower_size * 0.5f;
        const float half_road = road_width * 0.5f;

        if (std::abs(position.x) + half_size > level_width * 0.5f || std::abs(position.y) + half_size > level_height * 0.5f)
        {
            return false;
        }

        // Check if tower is on a road

        for (std::size_t i = 1; i < waypoints.size(); ++i)
        {
            const auto start = waypoints[i - 1];
            const auto end = waypoints[i];

            const float min_x = std::min(start.x, end.x) - half_road;
            const float max_x = std::max(start.x, end.x) + half_road;
            const float min_y = std::min(start.y, end.y) - half_road;
            const float max_y = std::max(start.y, end.y) + half_road;

            if (position.x + half_size > min_x && position.x - half_size < max_x && position.y + half_size > min_y && position.y - half_size < max_y)
            {
                return false;
            }
        }

        return true;
    }
}