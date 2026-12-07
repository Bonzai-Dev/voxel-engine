#pragma once
#include <../../../../stl/include/engine/stl/memory.hpp>

namespace Engine::Renderer {
  class RendererResource: public RefCounted {
    public:
      RendererResource() = default;

      ~RendererResource() override = default;
  };
}