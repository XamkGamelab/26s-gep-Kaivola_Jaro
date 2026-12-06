#pragma once
#include "../core/component_interface.hpp"

namespace gep::components
{
    using component = core::component_interface;

    class [[nodiscard]] sprite : public component
    {
    public:
        using component::component;
    };
}