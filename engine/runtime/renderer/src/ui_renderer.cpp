#include <engine/renderer/scene_renderer.hpp>
#include <engine/renderer/ui_renderer.hpp>

namespace Engine::Renderer {
  UIRenderer::UIRenderer(const SharedPtr<RendererContext> &rendererContext) {
  }

  UIRenderer::~UIRenderer() = default;

  void UIRenderer::render(
    const SharedPtr<Application::GraphicsWindow> &window,
    std::uint32_t width,
    std::uint32_t height
  ) {
    // sceneRenderer->render(window, width, height);
  }

  void UIRenderer::createViewport(const SharedPtr<Application::GraphicsWindow> &window) {
    // sceneRenderer->createViewport(window);
  }
}
