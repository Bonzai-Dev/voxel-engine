#pragma once
#include <engine/stl/cstdint.hpp>
#include <engine/stl/string.hpp>
#include <engine/stl/memory.hpp>
#include <engine/application/platform_window.hpp>
#include "NRIDescs.h"

namespace Engine::Application {
  class GraphicsWindow: public stl::enable_intrusive_sharing {
    public:
      explicit GraphicsWindow(const WindowOptions& options);

      void setNativeWindow(const stl::intrusive_shared_ptr<PlatformWindow> &nativeWindow);

      stl::intrusive_shared_ptr<PlatformWindow> getNativeWindow() const;

      const stl::string &getTitle() const { return title; }

      stl::uint32_t getInitialWidth() const;
      stl::uint32_t getInitialHeight() const;

      stl::uint32_t getWidth() const;
      stl::uint32_t getHeight() const;

      bool isFullscreen() const { return fullscreen; }
      bool isResizable() const { return resizable; }
      bool windowShownBefore() const { return windowShownOnce; }

      nri::SwapChainFormat getFormat() const;

      /* Makes window visible */
      void show() const;

      /* Makes window invisible */
      void hide() const;

      void minimize() const;
      void maximize() const;

      void resize(stl::uint32_t width, stl::uint32_t height) const;

      /* Request that the size and position of a minimized or maximized window be restored */
      void restore() const;

    private:
      stl::intrusive_shared_ptr<PlatformWindow> nativeWindow;

      stl::string title;

      const stl::uint32_t initialWidth;
      const stl::uint32_t initialHeight;

      bool fullscreen;
      bool resizable;

      bool windowShownOnce = false;
  };
}
