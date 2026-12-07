#pragma once
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <memory>
#include <../../../../stl/include/engine/stl/memory.hpp>
#include "renderer_resource.hpp"

namespace Engine::Application {
  class GraphicsWindow;
}

namespace Engine::Renderer {
  class RendererContext;
}

namespace Engine::World {
  class SceneRenderer;
}

namespace Engine::Renderer {
  class UIRenderer: public RendererResource {
    public:
      explicit UIRenderer(const SharedPtr<RendererContext> &context);

      ~UIRenderer() override;

      void render(
        const SharedPtr<Application::GraphicsWindow> &window,
        stl::uint32_t width,
        stl::uint32_t height
      );

      void createViewport(const SharedPtr<Application::GraphicsWindow> &window);

    private:
  };
}
