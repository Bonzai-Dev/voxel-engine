#include <engine/graphics/graphics_window.hpp>

namespace Engine::Application {
  GraphicsWindow::GraphicsWindow(const WindowOptions &options):
  title(options.title),
  initialWidth(options.width),
  initialHeight(options.height),
  fullscreen(options.fullScreen),
  resizable(options.resizable) {
  }

  nri::SwapChainFormat GraphicsWindow::getFormat() const {
    return this->nativeWindow->getFormat();
  }

  void GraphicsWindow::setNativeWindow(const stl::intrusive_shared_ptr<PlatformWindow> &window) {
    this->nativeWindow = window;
  }

  stl::uint32_t GraphicsWindow::getInitialWidth() const {
    return initialWidth;
  }

  stl::uint32_t GraphicsWindow::getInitialHeight() const {
    return initialHeight;
  }

  stl::uint32_t GraphicsWindow::getWidth() const {
    if (!nativeWindow)
      return 0;

    return nativeWindow->getPixelWidth();
  }

  stl::uint32_t GraphicsWindow::getHeight() const {
    if (!nativeWindow)
      return 0;

    return nativeWindow->getPixelHeight();
  }

  void GraphicsWindow::show() const {
    nativeWindow->show();
  }

  void GraphicsWindow::hide() const {
    nativeWindow->hide();
  }

  void GraphicsWindow::minimize() const {
    nativeWindow->minimize();
  }

  void GraphicsWindow::maximize() const {
    nativeWindow->maximize();
  }

  void GraphicsWindow::resize(stl::uint32_t width, stl::uint32_t height) const {
    nativeWindow->resize(width, height);
  }

  void GraphicsWindow::restore() const {
    nativeWindow->restore();
  }

  stl::intrusive_shared_ptr<PlatformWindow> GraphicsWindow::getNativeWindow() const {
    return nativeWindow;
  }
}
