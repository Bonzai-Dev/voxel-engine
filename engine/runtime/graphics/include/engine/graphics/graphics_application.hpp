#pragma once
#include <memory>
#include <utility>
#include <engine/stl/vector.hpp>
#include <engine/stl/memory.hpp>
#include <engine/events/event.hpp>
#include <engine/application/platform_application.hpp>

namespace Engine::Application {
  class UIRenderer;
}

namespace Engine::World {
  class SceneRenderer;
}

namespace Engine::RHI {
  struct Queue;
  struct SwapChain;
}

namespace Engine::Renderer {
  class RendererContext;
}

namespace Engine::Events {
  class WindowShown;
  class WindowHidden;
  class WindowResized;
  class WindowFocusGained;
  class WindowFocusLost;
  class WindowMinimized;
  class WindowMaximized;
  class WindowRestored;
  class WindowClosed;
  class WindowExposed;
  class WindowMouseMotion;
  class WindowMouseEnter;
  class WindowMouseLeave;

  class KeyPressedEvent;
  class KeyReleasedEvent;
}

namespace Engine::Application {
  class PlatformWindow;
  class PlatformApplication;
}

namespace Engine::Application {
  class GraphicsWindow;

  class GraphicsApplication {
    public:
      explicit GraphicsApplication(const stl::intrusive_shared_ptr<Renderer::RendererContext> &rendererContext);

      virtual ~GraphicsApplication();

      virtual stl::intrusive_shared_ptr<GraphicsWindow> addWindow(
        const stl::intrusive_shared_ptr<GraphicsWindow> &graphicalWindow,
        bool showImmediately
      ) const;

      void pollInputs() const;

    protected:
      stl::intrusive_shared_ptr<PlatformApplication> platformApplication;

    private:
      mutable Events::EventDispatcher eventDispatcher;

      mutable stl::vector<stl::intrusive_shared_ptr<GraphicsWindow>> windows;

      stl::intrusive_shared_ptr<Renderer::RendererContext> rendererContext;

      void onWindowShow(const Events::WindowShown &event);
      void onWindowHide(const Events::WindowHidden &event);
      void onWindowResize(const Events::WindowResized &event);
      void onWindowFocusGained(const Events::WindowFocusGained &event);
      void onWindowFocusLost(const Events::WindowFocusLost &event);
      void onWindowMinimized(const Events::WindowMinimized &event);
      void onWindowMaximized(const Events::WindowMaximized &event);
      void onWindowRestored(const Events::WindowRestored &event);
      void onWindowClose(const Events::WindowClosed &event);
      void onWindowExposed(const Events::WindowExposed &event);
      void onWindowMouseMotion(const Events::WindowMouseMotion &event);
      void onWindowMouseEnter(const Events::WindowMouseEnter &event);
      void onWindowMouseLeave(const Events::WindowMouseLeave &event);

      void onKeyPressed(const Events::KeyPressedEvent &event);
      void onKeyReleased(const Events::KeyReleasedEvent &event);
  };
}
