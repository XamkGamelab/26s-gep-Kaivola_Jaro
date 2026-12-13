#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3/SDL_log.h>
#include "../renderer/texture.hpp"
#include "../renderer/shader.hpp"

namespace gep::core
{
    class resource_manager
    {
    public:
        auto get_texture(const std::string& path) const -> std::shared_ptr<renderer::texture>
        {
            auto it = textures.find(path);
            return it == textures.end() ? nullptr : it->second;
        }

        auto load_texture(const std::string& path) -> std::shared_ptr<renderer::texture>
        {
            if (auto texture = get_texture(path))
                return texture;

            auto texture = std::make_shared<renderer::texture>(path);
            if (!texture->get_id())
            {
                SDL_Log("Texture failed: %s", path.c_str());
                return nullptr;
            }

            textures.emplace(path, texture);
            return texture;
        }

        auto get_shader(const std::string& vertex_path, const std::string& fragment_path) const -> std::shared_ptr<renderer::shader>
        {
            auto it = shaders.find(vertex_path + "|" + fragment_path);
            return it == shaders.end() ? nullptr : it->second;
        }

        auto load_shader(const std::string& vertex_path, const std::string& fragment_path) -> std::shared_ptr<renderer::shader>
        {
            if (auto shader = get_shader(vertex_path, fragment_path))
                return shader;

            auto shader = std::make_shared<renderer::shader>(vertex_path, fragment_path);
            if (!shader->get_id())
            {
                SDL_Log("Shader load failed");
                return nullptr;
            }

            shaders.emplace(vertex_path + "|" + fragment_path, shader);
            return shader;
        }

    private:
        std::unordered_map<std::string, std::shared_ptr<renderer::texture>> textures;
        std::unordered_map<std::string, std::shared_ptr<renderer::shader>> shaders;
    };
}