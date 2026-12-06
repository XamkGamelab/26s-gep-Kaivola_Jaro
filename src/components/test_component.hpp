#pragma once
#include "../core/component_interface.hpp"
#include <SDL3/SDL_log.h>

namespace gep::components
{
	class test_component : public core::component_interface
	{
	public:
		using core::component_interface::component_interface;

		auto update(float delta_time) -> void override
		{
			SDL_Log("Test update: %f", delta_time);
		}
	};
}