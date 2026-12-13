#include "shader.hpp"
#include "../core/file_loader.hpp"
#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>
#include <optional>
#include <utility>

namespace gep::renderer
{
	shader::shader(std::string_view v_path, std::string_view f_path)
	{
		auto v = core::load_text_file(v_path);
		auto f = core::load_text_file(f_path);
		if (!v || !f) return;
		auto vs = glCreateShader(GL_VERTEX_SHADER);
		auto fs = glCreateShader(GL_FRAGMENT_SHADER);
		if (compile_shader(vs, v->c_str()) && compile_shader(fs, f->c_str()))
		{
			id = glCreateProgram();
			glAttachShader(id, vs); glAttachShader(id, fs); glLinkProgram(id);
			int status = 0;
			glGetProgramiv(id, GL_LINK_STATUS, &status);
			if (!status) { SDL_LogError(SDL_LOG_CATEGORY_GPU, "Shader link failed"); clear(); }
		}
		glDeleteShader(vs); glDeleteShader(fs);
	}
	auto shader::set_vec4(const char* name, const glm::vec4& value) const noexcept -> void
	{
		int32_t location = -1;
		if (try_get_uniform_location(name, location)) glUniform4fv(location, 1, glm::value_ptr(value));
	}

	shader::~shader()
	{
		clear();
	}

	auto shader::bind() const noexcept -> void
	{
		glUseProgram(id);
	}

	auto shader::clear() -> void
	{
		if (id != 0)
		{
			glDeleteProgram(id);
			id = 0;
		}
	}

	auto shader::set_int(const char* name, int32_t value) const noexcept -> void
	{
		int32_t location = -1;
		if (!try_get_uniform_location(name, location))
		{
			return;
		}

		glUniform1i(location, value);
	}

	auto shader::set_mat4x4(const char* name, const glm::mat4x4& value) const noexcept -> void
	{
		int32_t location = -1;
		if (!try_get_uniform_location(name, location))
		{
			return;
		}

		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}

	shader::shader(shader&& rhs) noexcept
		: id(std::exchange(rhs.id, 0))
	{}

	shader& shader::operator=(shader&& rhs) noexcept
	{
		if (this == &rhs)
		{
			return *this;
		}

		clear();

		id = std::exchange(rhs.id, 0);
		return *this;
	}

	auto shader::compile_shader(uint32_t shader, const char* source) const -> bool
	{
		glShaderSource(shader, 1, &source, nullptr);
		glCompileShader(shader);

		int32_t status = 0;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
		if (status != 0)
		{
			return true;
		}

		int32_t log_length;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
		std::string log = std::string((std::size_t)log_length, ' ');
		glGetShaderInfoLog(shader, log_length, nullptr, &log[0]);
		SDL_LogError(SDL_LOG_CATEGORY_GPU,
			"Frag shader compile failed: %s", log.c_str());

		return false;
	}

	auto shader::try_get_uniform_location(const char* name, int32_t& location) const noexcept -> bool
	{
		location = glGetUniformLocation(id, name);
		if (location < 0)
		{
			SDL_LogError(SDL_LOG_CATEGORY_GPU,
				"Shader %i could not find uniform ""%s""", id, name);
			return false;
		}

		return true;
	}
}