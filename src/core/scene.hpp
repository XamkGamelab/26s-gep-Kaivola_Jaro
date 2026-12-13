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
    class scene
    {
    public:
        scene(float width, float height, float size = 5.0f) : scene_camera(width, height, size)
        {
        
        }

        auto add_game_object() -> game_object*
        {
            objects.push_back(std::make_unique<game_object>());
            return objects.back().get();
        }

        auto remove_game_object(game_object* object) -> void
        {
            std::erase_if(objects, [object](const auto& ptr)
                {
                    return ptr.get() == object;
                });
        }

        auto get_game_objects() const -> const std::vector<std::unique_ptr<game_object>>&
        {
            return objects;
        }

        auto get_camera() -> renderer::camera&
        {
            return scene_camera;
        }

        auto update(float delta_time) -> void
        {
            for (auto& object : objects)
            {
                object->update(delta_time);
            }
        }

        auto render(const renderer::renderer_2d& renderer) const -> void
        {
            std::vector<components::sprite*> sprites;

            for (const auto& object : objects)
            {
                if (auto* sprite = object->get_component<components::sprite>())
                {
                    sprites.push_back(sprite);
                }
            }

            std::stable_sort(sprites.begin(), sprites.end(), [](auto* a, auto* b)
                {
                    return a->get_layer() < b->get_layer();
                });

            for (auto* sprite : sprites)
            {
                sprite->render(renderer, scene_camera);
            }
        }

    private:
        renderer::camera scene_camera;
        std::vector<std::unique_ptr<game_object>> objects;
    };
}