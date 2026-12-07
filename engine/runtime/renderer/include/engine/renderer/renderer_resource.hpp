#pragma once
#include <engine/stl/memory.hpp>

namespace Engine::Renderer {
  class RendererResource: public stl::enable_intrusive_sharing {
    public:
      RendererResource() = default;

      ~RendererResource() override = default;
  };
}