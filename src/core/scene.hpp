#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "game_object.hpp"
#include "../components/sprite.hpp"
#include "../renderer/camera.hpp"
#include "../renderer/renderer2D.hpp"

namespace gep::core
{
    class [[nodiscard]] scene
    {
    public:
        scene(float width, float height, float size = 5.0f) : scene_camera(width, height, size)
        {
        
        }

        auto add_game_object() -> game_object*
        {
            auto object = std::make_unique<game_object>();

            auto* object_ptr = object.get();

            game_objects.push_back(std::move(object));

            return object_ptr;
        }

        auto remove_game_object(game_object* object) -> void
        {
            std::erase_if(game_objects,
                [object](const auto& value)
                {
                    return value.get() == object;
                });
        }

        auto get_game_objects() const noexcept -> const std::vector<std::unique_ptr<game_object>>&
        {
            return game_objects;
        }

        auto get_camera() noexcept -> renderer::camera&
        {
            return scene_camera;
        }

        auto update(float delta_time) -> void
        {
            for (auto& object : game_objects)
            {
                object->update(delta_time);
            }
        }

        auto render(const renderer::renderer_2d& renderer) const -> void
        {
            std::vector<components::sprite*> sprites;

            for (const auto& object : game_objects)
            {
                auto* sprite = object->get_component<components::sprite>();

                if (sprite != nullptr)
                {
                    sprites.push_back(sprite);
                }
            }

            std::stable_sort(sprites.begin(), sprites.end(), [](const auto* a, const auto* b)
            {
                return a->get_layer() < b->get_layer();
            });

            for (const auto* sprite : sprites)
            {
                sprite->render(renderer, scene_camera);
            }
        }

    private:
        renderer::camera scene_camera;

        std::vector<std::unique_ptr<game_object>> game_objects;
    };
}