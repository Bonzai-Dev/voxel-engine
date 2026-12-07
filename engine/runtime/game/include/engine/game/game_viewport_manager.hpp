#pragma once
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <../../../../stl/include/engine/stl/unordered_map.hpp>
#include <engine/core/vector.hpp>
#include <NRI.h>
#include <../../../../stl/include/engine/stl/memory.hpp>
#include <engine/graphics/viewport_manager.hpp>

namespace Engine::Application {
  class UIRenderer;
  class GraphicsWindow;
}

namespace Engine::Renderer {
  class RendererContext;
}

namespace Engine::World {
  class SceneRenderer;
}

namespace Engine::Game {
  class GameViewportManager: public Application::ViewportManager {
    public:
      GameViewportManager(const SharedPtr<Renderer::RendererContext> &rendererContext);

      ~GameViewportManager() override;

      void createViewport(const SharedPtr<Application::GraphicsWindow> &window) const override;

      void render(const SharedPtr<Application::GraphicsWindow> &window) const override;

    private:
      struct SwapChain;

      mutable stl::unordered_map<const SharedPtr<Application::GraphicsWindow>*, SwapChain> swapChains;
      nri::Queue *graphicsQueue;
      nri::Fence *frameFence;
      nri::Buffer *geometryBuffer = nullptr;

      nri::Buffer *sceneBuffer = nullptr;

      mutable stl::uint64_t frameCount = 0;

      stl::vector<nri::Memory*> memoryAllocations;

      SharedPtr<Renderer::RendererContext> rendererContext;
  };
}
