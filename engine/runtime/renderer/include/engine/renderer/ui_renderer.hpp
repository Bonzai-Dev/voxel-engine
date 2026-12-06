#pragma once
#include <cstdint>
#include <memory>
#include <engine/core/shared_pointer.hpp>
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
        uint32_t width,
        uint32_t height
      );

      void createViewport(const SharedPtr<Application::GraphicsWindow> &window);

    private:
  };
}
