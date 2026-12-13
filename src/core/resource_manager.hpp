#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3/SDL_log.h>
#include "../renderer/texture.hpp"
#include "../renderer/shader.hpp"

namespace gep::core
{
    class [[nodiscard]] resource_manager
    {
    public:
        auto get_texture(const std::string& path) -> std::shared_ptr<renderer::texture>
        {
            auto it = textures.find(path);

            if (it != textures.end())
            {
                return it->second;
            }

            return nullptr;
        }

        auto load_texture(const std::string& path) -> std::shared_ptr<renderer::texture>
        {
            if (auto existing = get_texture(path))
            {
                return existing;
            }

            auto value = std::make_shared<renderer::texture>(path);

            if (value->get_id() == 0)
            {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Texture loading failed: %s", path.c_str());

                return nullptr;
            }

            textures.emplace(path, value);

            return value;
        }

        auto get_shader(const std::string& vertex_path, const std::string& fragment_path) -> std::shared_ptr<renderer::shader>
        {
            auto key = vertex_path + "|" + fragment_path;
            auto it = shaders.find(key);

            if (it != shaders.end())
            {
                return it->second;
            }

            return nullptr;
        }

        auto load_shader(const std::string& vertex_path, const std::string& fragment_path) -> std::shared_ptr<renderer::shader>
        {
            if (auto existing = get_shader(vertex_path, fragment_path))
            {
                return existing;
            }

            auto value = std::make_shared<renderer::shader>(vertex_path, fragment_path);

            if (value->get_id() == 0)
            {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Shader loading failed: %s, %s", vertex_path.c_str(), fragment_path.c_str());

                return nullptr;
            }

            auto key = vertex_path + "|" + fragment_path;

            shaders.emplace(key, value);

            return value;
        }

    private:
        std::unordered_map<std::string, std::shared_ptr<renderer::texture>> textures;
        std::unordered_map<std::string, std::shared_ptr<renderer::shader>> shaders;
    };
}