#pragma once
#include <engine/stl/memory.hpp>

namespace Engine::Application {
  class GraphicsWindow;

  class ViewportManager {
    public:
      virtual ~ViewportManager() = default;

      virtual void createViewport(const stl::intrusive_shared_ptr<GraphicsWindow> &window) const = 0;

      virtual void render(const stl::intrusive_shared_ptr<GraphicsWindow> &window) const = 0;

    private:

  };
}