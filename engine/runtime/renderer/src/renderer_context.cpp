#include <stdexcept>
#include <string>
#include <../../stl/include/engine/stl/cstddef.hpp>
#include <../../stl/include/engine/stl/cstdint.hpp>
#include <../../stl/include/engine/stl/vector.hpp>
#include <engine/renderer/renderer_context.hpp>
#include <Extensions/NRISwapChain.h>
#include <Extensions/NRIDeviceCreation.h>
// #include "slang-com-ptr.h"

namespace {
  using namespace Engine;

  // inline Slang::ComPtr<slang::IGlobalSession> slangGlobalSession;

  constexpr nri::VKBindingOffsets VK_BINDING_OFFSETS = {0, 128, 32, 64};

  void checkNri(nri::Result result) {
    if (result != nri::Result::SUCCESS) {
      throw std::runtime_error(
        std::to_string(static_cast<int>(result))
      );
    }
  }

}

namespace Engine::Renderer {
  RendererContext::RendererContext() {
    // SlangGlobalSessionDesc desc = {};
    // slang::createGlobalSession(&desc, slangGlobalSession.writeRef());

    stl::uint32_t adapterCount = 0;
    checkNri(nri::nriEnumerateAdapters(nullptr, adapterCount));

    stl::vector<nri::AdapterDesc> adapters(adapterCount);
    checkNri(nri::nriEnumerateAdapters(adapters.data(), adapterCount));

    const nri::AdapterDesc *selectedAdapter = nullptr;
    for (const auto &adapter: adapters) {
      if (adapter.supportedGraphicsAPIs & nri::GraphicsAPI::VK) {
        selectedAdapter = &adapter;
        break;
      }
    }

    if (!selectedAdapter)
      throw std::runtime_error("No adapter supports Vulkan");

    nri::DeviceCreationDesc deviceDesc = {};
    deviceDesc.graphicsAPI = nri::GraphicsAPI::VK;
    deviceDesc.adapterDesc = selectedAdapter;
    deviceDesc.vkBindingOffsets = VK_BINDING_OFFSETS;
#ifdef ENGINE_DEBUG
    deviceDesc.enableNRIValidation = true;
    deviceDesc.enableGraphicsAPIValidation = true;
#endif
    checkNri(nri::nriCreateDevice(deviceDesc, renderingDevice));

    try {
      const auto loadInterface = [this](const char *name, stl::size_t size, void *interface) {
        checkNri(nri::nriGetInterface(*renderingDevice, name, size, interface));
      };
      const auto loadOptionalInterface = [this](const char *name, stl::size_t size, void *interface) {
        const nri::Result result = nri::nriGetInterface(*renderingDevice, name, size, interface);
        if (result != nri::Result::UNSUPPORTED)
          checkNri(result);
      };

      loadInterface(
        NRI_INTERFACE(nri::CoreInterface),
        static_cast<nri::CoreInterface*>(this)
      );
      loadOptionalInterface(
        NRI_INTERFACE(nri::DescriptorHeapInterface),
        static_cast<nri::DescriptorHeapInterface*>(this)
      );
      loadInterface(
        NRI_INTERFACE(nri::HelperInterface),
        static_cast<nri::HelperInterface*>(this)
      );
      loadOptionalInterface(
        NRI_INTERFACE(nri::LowLatencyInterface),
        static_cast<nri::LowLatencyInterface*>(this)
      );
      loadOptionalInterface(
        NRI_INTERFACE(nri::MeshShaderInterface),
        static_cast<nri::MeshShaderInterface*>(this)
      );
      loadOptionalInterface(
        NRI_INTERFACE(nri::RayTracingInterface),
        static_cast<nri::RayTracingInterface*>(this)
      );
      loadInterface(
        NRI_INTERFACE(nri::StreamerInterface),
        static_cast<nri::StreamerInterface*>(this)
      );
      loadInterface(
        NRI_INTERFACE(nri::SwapChainInterface),
        static_cast<nri::SwapChainInterface*>(this)
      );
      loadInterface(
        NRI_INTERFACE(nri::UpscalerInterface),
        static_cast<nri::UpscalerInterface*>(this)
      );
    } catch (...) {
      nri::nriDestroyDevice(renderingDevice);
      throw;
    }
  }

  RendererContext::~RendererContext() {
    if (!renderingDevice)
      return;

    DeviceWaitIdle(renderingDevice);
    nri::nriDestroyDevice(renderingDevice);
  }
}
