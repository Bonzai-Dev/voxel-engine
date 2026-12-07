#include <engine/renderer/scene_renderer.hpp>
#include <engine/renderer/ui_renderer.hpp>

namespace Engine::Renderer {
  UIRenderer::UIRenderer(const stl::intrusive_shared_ptr<RendererContext> &rendererContext) {
  }

  UIRenderer::~UIRenderer() = default;

  void UIRenderer::render(
    const stl::intrusive_shared_ptr<Application::GraphicsWindow> &window,
    stl::uint32_t width,
    stl::uint32_t height
  ) {
    // sceneRenderer->render(window, width, height);
  }

  void UIRenderer::createViewport(const stl::intrusive_shared_ptr<Application::GraphicsWindow> &window) {
    // sceneRenderer->createViewport(window);
  }
}
