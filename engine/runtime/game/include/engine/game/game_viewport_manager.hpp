#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <NRI.h>
#include <engine/core/shared_pointer.hpp>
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

      mutable std::unordered_map<const SharedPtr<Application::GraphicsWindow>*, SwapChain> swapChains;
      nri::Queue *graphicsQueue;
      nri::Fence *frameFence;
      nri::Buffer *geometryBuffer = nullptr;

      nri::Buffer *sceneBuffer = nullptr;

      mutable uint64_t frameCount = 0;

      std::vector<nri::Memory*> memoryAllocations;

      SharedPtr<Renderer::RendererContext> rendererContext;
  };
}
