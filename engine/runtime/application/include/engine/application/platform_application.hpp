#pragma once
#include <memory>
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <engine/core/string.hpp>
#include <../../../../stl/include/engine/stl/memory.hpp>
#include <../../../../stl/include/engine/stl/vector.hpp>

namespace Engine::Application {
  struct MonitorInfo {
    stl::string name;

    stl::uint32_t monitorId = 0;
    stl::uint32_t nativeWidth = 0;
    stl::uint32_t nativeHeight = 0;
    stl::uint32_t dpi = 0;
  };

  struct DisplayInfo {
    MonitorInfo *primaryDisplay;
    stl::vector<MonitorInfo> monitorInfo;
  };

  class PlatformApplication: public RefCounted {
    public:
      explicit PlatformApplication();

      PlatformApplication(const PlatformApplication &other) = delete;

      PlatformApplication &operator=(const PlatformApplication &other) = delete;

      PlatformApplication(PlatformApplication &&other) = delete;

      PlatformApplication &operator=(PlatformApplication &&other) = delete;

      ~PlatformApplication() override;

      void getDisplayInfo(DisplayInfo &info) const;

      virtual void pollInputs() const;

    private:
      mutable bool running = true;
  };
}
