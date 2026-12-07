#pragma once
#include <../../../../stl/include/engine/stl/memory.hpp>
#include "renderer_resource.hpp"

namespace Engine::Application {
  class GraphicsWindow;
}

namespace Engine::Renderer {
  class RendererContext;
}

namespace Engine::Renderer {
  // TODO: Base class for other kinds of scene renderers
  class SceneRenderer: public RendererResource {
    public:
      explicit SceneRenderer(const SharedPtr<RendererContext> &rendererContext);

      ~SceneRenderer() override;

    private:
      SharedPtr<RendererContext> context;
  };
}
