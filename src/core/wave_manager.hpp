#pragma once
#include <vector>
#include <algorithm>
#include <random>
#include <optional>
#include <cstddef>

#include "../components/enemy.hpp"

namespace gep::core
{
    class [[nodiscard]] wave_manager
    {
    public:
        wave_manager();

        auto update(float delta_time, bool enemies_alive) -> std::optional<components::enemy_type>;

        auto get_current_wave() const noexcept -> int;
        auto get_wave_count() const noexcept -> int;
        auto get_remaining() const noexcept -> int;
        auto is_finished() const noexcept -> bool;

    private:
        std::vector<std::vector<components::enemy_type>> waves;

        std::size_t current_wave{ 0 };
        std::size_t next_enemy{ 0 };

        float spawn_interval{ 1.0f };
        float spawn_timer{ 0.0f };

        bool finished{ false };
    };

    inline wave_manager::wave_manager()
    {
        using components::enemy_type;

        // Wave 1

        waves.push_back({});

        waves[0].insert(waves[0].end(), 3, enemy_type::fast);

        waves[0].insert(waves[0].end(), 2, enemy_type::normal);

        waves[0].insert(waves[0].end(), 1, enemy_type::tank);
            

        // Wave 2

        waves.push_back({});

        waves[1].insert(waves[1].end(), 5, enemy_type::fast);

        waves[1].insert(waves[1].end(), 6, enemy_type::normal);

        waves[1].insert(waves[1].end(), 3, enemy_type::tank);

        // Wave 3

        waves.push_back({});

        waves[2].insert(waves[2].end(), 10, enemy_type::fast);

        waves[2].insert(waves[2].end(), 8, enemy_type::normal);

        waves[2].insert(waves[2].end(), 5, enemy_type::tank);


        std::random_device device;
        std::mt19937 generator{ device() };

        for (auto& wave : waves)
        {
            std::shuffle(wave.begin(), wave.end(), generator);
        }
    }

    inline auto wave_manager::update(float delta_time, bool enemies_alive) -> std::optional<components::enemy_type>
    {
        if (finished)
            return std::nullopt;

        if (next_enemy >= waves[current_wave].size())
        {

            if (enemies_alive)
                return std::nullopt;

            if (current_wave + 1 >= waves.size())
            {
                finished = true;

                return std::nullopt;
            }

            ++current_wave;

            next_enemy = 0;
            spawn_timer = 0.0f;
        }

        spawn_timer += delta_time;

        if (spawn_timer >= spawn_interval)
        {
            spawn_timer -= spawn_interval;

            return waves[current_wave][next_enemy++];
        }

        return std::nullopt;
    }

    inline auto wave_manager::get_current_wave() const noexcept -> int
    {
        return static_cast<int>(current_wave + 1);
    }

    inline auto wave_manager::get_wave_count() const noexcept -> int
    {
        return static_cast<int>(waves.size());
    }

    inline auto wave_manager::get_remaining() const noexcept -> int
    {
        return static_cast<int>(waves[current_wave].size() - next_enemy);
    }

    inline auto wave_manager::is_finished() const noexcept -> bool
    {
        return finished;
    }
}