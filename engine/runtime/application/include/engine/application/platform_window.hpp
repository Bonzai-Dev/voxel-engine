#pragma once
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <../../../../stl/include/engine/stl/string.hpp>
#include <../../../../stl/include/engine/stl/memory.hpp>
#include <NRIDescs.h>
#include <Extensions/NRISwapChain.h>

struct SDL_Window;

namespace Engine::Application {
  struct WindowOptions {
    stl::string title = "Window";

    stl::uint32_t width = 800;
    stl::uint32_t height = 600;

    bool focusWhenFirstShown = false;
    bool fullScreen = false;
    bool resizable = true;
  };

  class PlatformWindow: public RefCounted {
    public:
      explicit PlatformWindow(
        const WindowOptions &windowOptions
      );

      PlatformWindow(const PlatformWindow &other) = delete;

      PlatformWindow &operator=(const PlatformWindow &other) = delete;

      PlatformWindow(PlatformWindow &&other) = delete;

      PlatformWindow &operator=(PlatformWindow &&other) = delete;

      ~PlatformWindow() override;

      stl::uint32_t getPixelWidth() const;
      stl::uint32_t getPixelHeight() const;

      stl::uint32_t getWindowWidth() const;
      stl::uint32_t getWindowHeight() const;

      /* Returns the content scale of the display */
      float getDPIScaleFactor() const;

      void show();
      void hide();

      void minimize() const;
      void maximize() const;

      void resize(stl::uint32_t width, stl::uint32_t height) const;
      void restore() const;

      void *getHandle() const { return window; }

      nri::SwapChainFormat getFormat() const; // TODO: move this into graphics window?

    protected:
      SDL_Window *window = nullptr;
  };
}
