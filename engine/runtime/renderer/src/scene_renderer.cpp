#include <../../stl/include/engine/stl/memory.hpp>
#include <engine/renderer/renderer_context.hpp>
#include <engine/renderer/scene_renderer.hpp>

namespace Engine::Renderer {
  SceneRenderer::SceneRenderer(const SharedPtr<RendererContext> &rendererContext): context(rendererContext) {
  }

  SceneRenderer::~SceneRenderer() {

  }
}
