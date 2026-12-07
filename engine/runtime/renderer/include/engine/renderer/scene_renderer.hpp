#pragma once
#include <engine/stl/memory.hpp>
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
      explicit SceneRenderer(const stl::intrusive_shared_ptr<RendererContext> &rendererContext);

      ~SceneRenderer() override;

    private:
      stl::intrusive_shared_ptr<RendererContext> context;
  };
}
