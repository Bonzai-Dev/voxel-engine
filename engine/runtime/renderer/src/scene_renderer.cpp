#include <core/shared_pointer.hpp>
#include <renderer/renderer_context.hpp>
#include <renderer/scene_renderer.hpp>

namespace Engine::Renderer {
  SceneRenderer::SceneRenderer(const SharedPtr<RendererContext> &rendererContext): context(rendererContext) {
  }

  SceneRenderer::~SceneRenderer() {

  }
}
