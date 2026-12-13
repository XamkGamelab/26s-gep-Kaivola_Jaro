#include <glad/gl.h>
#include "game.hpp"

#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_mouse.h>

#include <SDL3_image/SDL_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "input/input_system.hpp"
#include "renderer/renderer2D.hpp"
#include "renderer/texture.hpp"

#include "core/game_object.hpp"
#include "components/sprite.hpp"

#include "core/transform.hpp"
#include "renderer/camera.hpp"
#include "time/TimeManager.h"

#include "core/resource_manager.hpp"
#include "core/scene.hpp"

#include "core/level.hpp"
#include "components/enemy.hpp"
#include "components/tower.hpp"
#include "core/wave_manager.hpp"
#include "core/ui.hpp"

namespace gep
{
    auto spawn_enemy(core::scene& scene, core::resource_manager& resources, const core::level& level, components::enemy_type type) -> core::game_object*
    {
        auto* object = scene.add_game_object();
        object->add_component<components::enemy>(type, level.get_waypoints(), resources);

        return object;
    }

    auto render_tower_attacks(const std::vector<core::game_object*>& towers, const renderer::renderer_2d& renderer, const renderer::camera& camera) -> void
    {
        for (auto* object : towers)
        {
            auto* tower = object->get_component<components::tower>();

            if (tower == nullptr || !tower->is_attacking())
                continue;

            const glm::vec2 start{
                object->get_transform().get_position()
            };

            const auto end = tower->get_attack_position();
            const auto direction = end - start;
            const auto position = (start + end) * 0.5f;
            const float length = glm::length(direction);
            const float rotation = std::atan2(direction.y, direction.x);

            core::transform transform{};

            transform.set_position({ position.x, position.y, 0.0f });

            transform.set_scale({ length, 0.05f, 1.0f });

            transform.set_rotation(glm::angleAxis(rotation, glm::vec3{ 0.0f, 0.0f, 1.0f }));

            renderer.draw_quad(transform, nullptr, camera, tower->get_attack_color());
        }
    }

    enum class game_state
    {
        playing,
        victory,
        defeat
    };
}

auto gep::game::init() noexcept -> bool
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
			"SDL_Init failed: %s", SDL_GetError());
		return false;
	}

	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	window_handle = SDL_CreateWindow("Gep", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	if (window_handle == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "SDL_CreateWindow failed: %s", SDL_GetError());
		return false;
	}

	gl_context = SDL_GL_CreateContext(window_handle);
	auto version = gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
	if (version == 0)
	{
		SDL_LogError(SDL_LOG_CATEGORY_SYSTEM, "SDL_GL_CreateContext failed: %s", SDL_GetError());
		return false;
	}

	int32_t major, minor, profile;
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minor);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, &profile);

	SDL_Log("OpenGL version: %i.%i - Profile: %i", major, minor, profile);
	SDL_Log("GLAD version: %i.%i", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));

	glEnable(GL_BLEND);
	glClearColor(58 / 255.f, 51 / 255.f, 51 / 255.f, 1.0f);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return true;
}

auto gep::game::run() -> void
{
    while (run_level())
    {
    }
}

auto gep::game::run_level() -> bool
{
    int32_t window_width;
    int32_t window_height;

    SDL_GetWindowSize(window_handle, &window_width, &window_height);

    auto& input_system = input::input_system::instance();

    core::resource_manager resources{};
    renderer::renderer_2d renderer{ resources };

    core::scene scene{
        static_cast<float>(window_width),
        static_cast<float>(window_height),
        5.0f
    };

    core::ui ui{
    resources,
    static_cast<float>(window_width),
    static_cast<float>(window_height)
    };

    auto& camera = scene.get_camera();

    glViewport(0, 0, window_width, window_height);

    core::level level{ scene, resources };
    std::vector<core::game_object*> enemies;
    std::vector<core::game_object*> towers;

    components::tower_type selected_tower = components::tower_type::quick;

    constexpr float tower_size = 0.8f;

    core::wave_manager wave_manager{};

    int money{ 30 };
    int lives{ 5 };

    game_state state{ game_state::playing };

    auto* preview = scene.add_game_object();
    auto* preview_sprite = preview->add_component<components::sprite>();

    preview_sprite->set_size({ 0.8f, 0.8f });
    preview_sprite->set_layer(10);

    auto* range_preview = scene.add_game_object();
    auto* range_sprite = range_preview->add_component<components::sprite>();
    range_sprite->set_texture( resources.load_texture("assets/range.png"));
    range_sprite->set_layer(0);
    range_sprite->set_color( { 1.0f, 1.0f, 1.0f, 0.0f });

    float camera_speed = 5.0f;
    auto& time_manager = time::Time::Instance();
    bool is_running = true;

    while (is_running)
    {
        time_manager.Tick();

        const float delta_time = time_manager.GetDeltaTime();

        input_system.update();

        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                return false;
            }

            if (event.type == SDL_EVENT_WINDOW_RESIZED)
            {
                SDL_GetWindowSize(window_handle, &window_width, &window_height);

                camera.resize(static_cast<float>(window_width), static_cast<float>(window_height));
                ui.resize(static_cast<float>(window_width), static_cast<float>(window_height));

                glViewport(0, 0, window_width, window_height);
            }

            input_system.process_input(event);
        }

        glm::vec3 camera_direction{ 0.0f };

        if (input_system.is_key_pressed(SDLK_W))
            camera_direction.y += 1.0f;
        if (input_system.is_key_pressed(SDLK_S))
            camera_direction.y -= 1.0f;
        if (input_system.is_key_pressed(SDLK_A))
            camera_direction.x -= 1.0f;
        if (input_system.is_key_pressed(SDLK_D))
            camera_direction.x += 1.0f;

        if (glm::length(camera_direction) > 0.0f)
        {
            camera_direction = glm::normalize(camera_direction);
            camera.set_position(camera.get_position() + camera_direction * camera_speed * delta_time);
        }

        if (state != game_state::playing)
        {
            if (input_system.is_key_down(SDLK_R))
            {
                return true;
            }

            renderer.clear();

            scene.render(renderer);

            ui.render(renderer, lives, money, wave_manager.get_current_wave(), selected_tower);
            ui.render_game_over(renderer, state == game_state::victory);

            SDL_GL_SwapWindow(window_handle);

            continue;
        }

        float mouse_x;
        float mouse_y;

        SDL_GetMouseState(&mouse_x, &mouse_y);

        if (window_width > 0 && window_height > 0)
        {
            const bool mouse_over_ui = ui.is_mouse_over_ui(mouse_x, mouse_y);

            const bool mouse_clicked = input_system.is_mouse_down(SDL_BUTTON_LEFT);

            if (mouse_clicked && mouse_over_ui)
            {
                const auto clicked_tower = ui.get_clicked_tower(mouse_x, mouse_y);

                if (clicked_tower.has_value())
                {
                    selected_tower = clicked_tower.value();
                }
            }

            if (mouse_over_ui)
            {
                preview_sprite->set_color({ 1.0f, 1.0f, 1.0f, 0.0f });

                range_sprite->set_color({ 1.0f, 1.0f, 1.0f, 0.0f });
            }
            else
            {
                const glm::vec4 mouse_position
                {
                    2.0f * mouse_x / window_width - 1.0f,
                    1.0f - 2.0f * mouse_y / window_height,
                    0.0f,
                    1.0f
                };

                const auto inverse_matrix = glm::inverse(camera.get_projection_matrix() * camera.get_view_matrix());
                const auto world_position = inverse_matrix * mouse_position;

                const glm::vec2 placement_position
                {
                    world_position.x,
                    world_position.y
                };

                preview->get_transform().set_position({placement_position.x, placement_position.y, 0.0f});

                range_preview->get_transform().set_position({ placement_position.x, placement_position.y, 0.0f });

                const float range = components::tower::get_range(selected_tower);

                range_sprite->set_size({ range * 2.0f, range * 2.0f });

                bool valid = level.can_place_tower(placement_position, tower_size);

                for (auto* object : towers)
                {
                    const glm::vec2 tower_position
                    {
                        object->get_transform().get_position()
                    };

                    const auto difference = glm::abs(placement_position - tower_position);

                    if (difference.x < tower_size && difference.y < tower_size)
                    {
                        valid = false;
                        break;
                    }
                }

                const int construction_cost = components::tower::get_cost(selected_tower);

                const bool can_afford = money >= construction_cost;

                if (valid && can_afford)
                {
                    preview_sprite->set_color({ 0.3f, 1.0f, 0.3f, 0.6f });
                    range_sprite->set_color({ 0.3f, 1.0f, 0.3f, 0.5f });
                }
                else
                {
                    preview_sprite->set_color({ 1.0f, 0.2f, 0.2f, 0.6f });
                    range_sprite->set_color({ 1.0f, 0.2f, 0.2f, 0.5f });
                }

                if (mouse_clicked && valid && can_afford)
                {
                    auto* object = scene.add_game_object();

                    object->get_transform().set_position({ placement_position.x, placement_position.y, 0.0f });
                    auto* tower = object->add_component<components::tower>(selected_tower, enemies, resources);

                    towers.push_back(object);
                    money -= tower->get_cost();
                }
            
            }

            const int previous_wave = wave_manager.get_current_wave();
            const bool was_finished = wave_manager.is_finished();
            const auto enemy_to_spawn = wave_manager.update(delta_time, !enemies.empty());

            if (enemy_to_spawn.has_value())
            {
                enemies.push_back(spawn_enemy(scene, resources, level, enemy_to_spawn.value()));
            }
        }

        scene.update(delta_time);

        for (auto it = enemies.begin(); it != enemies.end();)
        {
            auto* object = *it;
            auto* enemy = object->get_component<components::enemy>();

            if (enemy->is_dead())
            {
                money += enemy->get_money();

                scene.remove_game_object(object);

                it = enemies.erase(it);
            }
            else if (enemy->has_reached_end())
            {
                lives = std::max(0, lives - enemy->get_damage());

                scene.remove_game_object(object);

                it = enemies.erase(it);
            }
            else
            {
                ++it;
            }
        }

        if (lives <= 0)
        {
            state = game_state::defeat;
        }

        else if (wave_manager.is_finished() && enemies.empty())
        {
            state = game_state::victory;
        }

        renderer.clear();

        scene.render(renderer);

        render_tower_attacks(towers, renderer, camera);

        ui.render(renderer, lives, money, wave_manager.get_current_wave(), selected_tower);

        if (state != game_state::playing)
        {
            ui.render_game_over( renderer, state == game_state::victory);
        }

        SDL_GL_SwapWindow(window_handle);

    }

    return false;

}

auto gep::game::shutdown() noexcept -> void
{
	if (gl_context != nullptr)
	{
		SDL_GL_DestroyContext(gl_context);
	}

	if (window_handle != nullptr)
	{
		SDL_DestroyWindow(window_handle);
	}

	SDL_Quit();
}