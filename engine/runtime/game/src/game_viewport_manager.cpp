#include <cstring>
#include <fstream>
#include <stdexcept>
#include <../../stl/include/engine/stl/array.hpp>
#include <engine/stl/cstddef.hpp>
#include <../../stl/include/engine/stl/cstdint.hpp>
#include <../../stl/include/engine/stl/vector.hpp>
#include <SDL3/SDL.h>

#include <engine/core/filesystem.hpp>
#include <../../stl/include/engine/stl/memory.hpp>
#include <engine/graphics/graphics_window.hpp>
#include <engine/renderer/renderer_context.hpp>
#include <engine/game/game_viewport_manager.hpp>
#include <engine/world/scene.hpp>
#include "engine/renderer/mesh.hpp"

namespace {
  constexpr Engine::stl::uint32_t framesInFlight = 3;

  const Engine::Renderer::Mesh triangleMesh {
    {
      {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}},
      {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}},
      {{ 0.0f,  0.5f, 0.0f}, {0.5f, 1.0f}},
    },
    {0, 1, 2},
    "triangle"
  };

  using namespace Engine;

  nri::Window getNriWindow(const Application::PlatformWindow *window) {
    auto *sdlWindow = static_cast<SDL_Window*>(window->getHandle());
    if (sdlWindow == nullptr) {
      throw std::runtime_error("Cannot create an NRI swap chain for a null window");
    }

    const SDL_PropertiesID properties = SDL_GetWindowProperties(sdlWindow);
    const char *driver = SDL_GetCurrentVideoDriver();
    if (properties == 0 || driver == nullptr) {
      throw std::runtime_error("Unable to query the SDL window's native handle");
    }

    nri::Window nriWindow = {};
#if defined(_WIN32)
    if (std::strcmp(driver, "windows") != 0) {
      throw std::runtime_error("NRI renderer requires SDL's Windows video driver");
    }
    nriWindow.windows.hwnd = SDL_GetPointerProperty(
      properties, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr
    );
#elif defined(__linux__)
    if (std::strcmp(driver, "x11") == 0) {
      nriWindow.x11.dpy = SDL_GetPointerProperty(
        properties, SDL_PROP_WINDOW_X11_DISPLAY_POINTER, nullptr
      );
      nriWindow.x11.window = static_cast<stl::uint64_t>(SDL_GetNumberProperty(
        properties, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0
      ));
    }
    else if (std::strcmp(driver, "wayland") == 0) {
      nriWindow.wayland.display = SDL_GetPointerProperty(
        properties, SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr
      );
      nriWindow.wayland.surface = SDL_GetPointerProperty(
        properties, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr
      );
    }
    else {
      throw std::runtime_error("NRI renderer requires SDL's X11 or Wayland video driver");
    }
#else
    (void)driver;
    (void)properties;
    throw std::runtime_error("NRI renderer does not yet support this SDL video driver");
#endif
    return nriWindow;
  }
}

namespace Engine::Game {
  struct Frame {
    nri::Texture *texture = nullptr;
    nri::Texture *depthTexture = nullptr;

    nri::Descriptor* depthAttachment = nullptr;
    nri::Descriptor *colorAttachment = nullptr;

    nri::Fence *acquireSemaphore = nullptr;
    nri::Fence *releaseSemaphore = nullptr;

    nri::CommandAllocator *commandAllocator = nullptr;
    nri::CommandBuffer *commandBuffer = nullptr;
  };

  struct GameViewportManager::SwapChain {
    nri::SwapChain *swapChain = nullptr;
    nri::PipelineLayout *pipelineLayout = nullptr;
    nri::Pipeline *pipeline = nullptr;
    stl::vector<Frame> images;
    stl::uint32_t width = 0;
    stl::uint32_t height = 0;
  };

  GameViewportManager::GameViewportManager(const stl::intrusive_shared_ptr<Renderer::RendererContext> &rendererContext):
    graphicsQueue(nullptr),
    frameFence(nullptr),
    rendererContext(rendererContext) {
    rendererContext->GetQueue(rendererContext->getDevice(), nri::QueueType::GRAPHICS, 0, graphicsQueue);
    (rendererContext->CreateFence(rendererContext->getDevice(), {}, frameFence));

    // Vertex buffer
    {
      const stl::uint64_t vertexBufferSize = triangleMesh.vertices.size() * sizeof(Renderer::Vertex);
      const stl::uint64_t indexBufferSize = triangleMesh.indices.size() * sizeof(stl::uint32_t);
      {
        nri::BufferDesc bufferDesc = {};
        bufferDesc.size = vertexBufferSize + indexBufferSize;
        bufferDesc.usage = nri::BufferUsageBits::VERTEX | nri::BufferUsageBits::INDEX;

        rendererContext->CreateBuffer(rendererContext->getDevice(), bufferDesc, geometryBuffer);

        nri::ResourceGroupDesc resourceGroupDesc = {};
        resourceGroupDesc.memoryLocation = nri::MemoryLocation::DEVICE;
        resourceGroupDesc.bufferNum = 1;
        resourceGroupDesc.buffers = &geometryBuffer;

        const stl::size_t allocationOffset = memoryAllocations.size();
        const stl::size_t allocationNum = rendererContext->CalculateAllocationNumber(
          rendererContext->getDevice(), resourceGroupDesc
        );
        memoryAllocations.resize(allocationOffset + allocationNum, nullptr);
        rendererContext->AllocateAndBindMemory(
          rendererContext->getDevice(), resourceGroupDesc, memoryAllocations.data() + allocationOffset
        );
      }

      {
        nri::Buffer *staging = nullptr;
        nri::BufferDesc stagingDesc = {};
        stagingDesc.size = indexBufferSize + vertexBufferSize;
        stagingDesc.usage = nri::BufferUsageBits::INDEX | nri::BufferUsageBits::VERTEX;
        rendererContext->CreateBuffer(rendererContext->getDevice(), stagingDesc, staging);


        nri::ResourceGroupDesc resourceGroupDesc = {};
        resourceGroupDesc.memoryLocation = nri::MemoryLocation::DEVICE_UPLOAD;
        resourceGroupDesc.bufferNum = 1;
        resourceGroupDesc.buffers = &staging;
        const stl::size_t allocationOffset = memoryAllocations.size();
        const stl::size_t allocationNum = rendererContext->CalculateAllocationNumber(
          rendererContext->getDevice(), resourceGroupDesc
        );
        memoryAllocations.resize(allocationOffset + allocationNum, nullptr);
        rendererContext->AllocateAndBindMemory(
          rendererContext->getDevice(), resourceGroupDesc, memoryAllocations.data() + allocationOffset
        );


        void *data = rendererContext->MapBuffer(*staging, 0, stagingDesc.size);
        // Upload vertices first
        memcpy(data, static_cast<const void*>(triangleMesh.vertices.data()), vertexBufferSize);
        memcpy(static_cast<stl::uint8_t*>(data) + vertexBufferSize, triangleMesh.indices.data(), indexBufferSize);

        rendererContext->UnmapBuffer(*staging);

        nri::CommandAllocator *allocator = nullptr;
        nri::CommandBuffer *commandBuffer = nullptr;

        rendererContext->CreateCommandAllocator(*graphicsQueue, allocator);
        rendererContext->CreateCommandBuffer(*allocator, commandBuffer);
        rendererContext->BeginCommandBuffer(*commandBuffer, nullptr);

        rendererContext->CmdCopyBuffer(
          *commandBuffer,
          *geometryBuffer,
          0,
          *staging,
          0,
          stagingDesc.size
        );

        rendererContext->EndCommandBuffer(*commandBuffer);

        nri::QueueSubmitDesc queueSubmitDesc = {};
        queueSubmitDesc.commandBuffers = &commandBuffer;
        queueSubmitDesc.commandBufferNum = 1;
        rendererContext->QueueSubmit(*graphicsQueue, queueSubmitDesc);

        rendererContext->QueueWaitIdle(graphicsQueue);

        rendererContext->DestroyCommandBuffer(commandBuffer);
        rendererContext->DestroyCommandAllocator(allocator);
        rendererContext->DestroyBuffer(staging);
      }
    }
  }

  GameViewportManager::~GameViewportManager() {
    rendererContext->DeviceWaitIdle(&rendererContext->getDevice());

    for (auto &entry: swapChains) {
      SwapChain &swapChain = entry.second;
      for (Frame &frame: swapChain.images) {
        if (frame.commandBuffer)
          rendererContext->DestroyCommandBuffer(frame.commandBuffer);
        if (frame.commandAllocator)
          rendererContext->DestroyCommandAllocator(frame.commandAllocator);
        if (frame.acquireSemaphore)
          rendererContext->DestroyFence(frame.acquireSemaphore);
        if (frame.releaseSemaphore)
          rendererContext->DestroyFence(frame.releaseSemaphore);
        if (frame.colorAttachment)
          rendererContext->DestroyDescriptor(frame.colorAttachment);
        if (frame.depthAttachment)
          rendererContext->DestroyDescriptor(frame.depthAttachment);
        if (frame.depthTexture)
          rendererContext->DestroyTexture(frame.depthTexture);
      }

      if (swapChain.pipeline)
        rendererContext->DestroyPipeline(swapChain.pipeline);
      if (swapChain.pipelineLayout)
        rendererContext->DestroyPipelineLayout(swapChain.pipelineLayout);
      if (swapChain.swapChain)
        rendererContext->DestroySwapChain(swapChain.swapChain);
    }

    if (frameFence)
      rendererContext->DestroyFence(frameFence);
    if (geometryBuffer)
      rendererContext->DestroyBuffer(geometryBuffer);
    for (nri::Memory *memory: memoryAllocations) {
      if (memory)
        rendererContext->FreeMemory(memory);
    }
  }

  // Renders to render target
  void GameViewportManager::render(const stl::intrusive_shared_ptr<Application::GraphicsWindow> &window) const {
    if (!swapChains.contains(&window))
      return;

    SwapChain &swapChain = swapChains.at(&window);
    stl::uint32_t frameIndex = frameCount % swapChain.images.size();

    const Frame &currentFrame = swapChain.images[frameIndex];
    nri::Fence *acquireSemaphore = currentFrame.acquireSemaphore;

    stl::uint32_t swapChainTextureIndex = 0;
    {
      if (frameCount >= swapChain.images.size())
        rendererContext->Wait(*frameFence, frameCount);

      nri::Result acquireResult = rendererContext->AcquireNextTexture(
        *swapChain.swapChain, *acquireSemaphore, swapChainTextureIndex
      );

      if (acquireResult == nri::Result::OUT_OF_DATE) {
        // createSwapChain(viewport, width, height);
        return;
      }
      if (acquireResult == nri::Result::NOT_READY)
        return;
    }

    const Frame &swapChainPresentFrame = swapChain.images[swapChainTextureIndex];
    nri::CommandBuffer *commandBuffer = swapChainPresentFrame.commandBuffer;

    rendererContext->BeginCommandBuffer(*commandBuffer, nullptr);
    {
      nri::TextureBarrierDesc textureBarriers = {};
      textureBarriers.texture = swapChainPresentFrame.texture;
      textureBarriers.after = {nri::AccessBits::COLOR_ATTACHMENT, nri::Layout::COLOR_ATTACHMENT};

      nri::BarrierDesc barrierDesc = {};
      barrierDesc.textureNum = 1;
      barrierDesc.textures = &textureBarriers;

      rendererContext->CmdBarrier(*commandBuffer, barrierDesc);

      nri::AttachmentDesc colorAttachment = {};
      colorAttachment.descriptor = swapChainPresentFrame.colorAttachment;

      nri::AttachmentDesc depthAttachment = {};
      depthAttachment.descriptor = swapChainPresentFrame.depthAttachment;

      nri::RenderingDesc renderingDesc = {};
      renderingDesc.colorNum = 1;
      renderingDesc.colors = &colorAttachment;
      renderingDesc.depth = depthAttachment;

      rendererContext->CmdBeginRendering(*commandBuffer, renderingDesc);
      {
        rendererContext->CmdSetPipelineLayout(*commandBuffer, nri::BindPoint::GRAPHICS, *swapChain.pipelineLayout);
        rendererContext->CmdSetPipeline(*commandBuffer, *swapChain.pipeline);

        const stl::uint64_t vertexDataSize = triangleMesh.vertices.size() * sizeof(Renderer::Vertex);
        rendererContext->CmdSetIndexBuffer(
          *commandBuffer, *geometryBuffer, vertexDataSize, nri::IndexType::UINT32
        );

        nri::VertexBufferDesc vertexBufferDesc = {};
        vertexBufferDesc.buffer = geometryBuffer;
        vertexBufferDesc.offset = 0;
        vertexBufferDesc.stride = sizeof(Renderer::Vertex);
        rendererContext->CmdSetVertexBuffers(*commandBuffer, 0, &vertexBufferDesc, 1);

        const nri::Viewport viewport = {
          0.0f, 0.0f,
          static_cast<float>(window->getWidth()), static_cast<float>(window->getHeight()),
          0.0f, 1.0f
        };
        rendererContext->CmdSetViewports(*commandBuffer, &viewport, 1);

        nri::Rect scissor = {
          0, 0,
          static_cast<nri::Dim_t>(window->getWidth()), static_cast<nri::Dim_t>(window->getHeight())
        };
        rendererContext->CmdSetScissors(*commandBuffer, &scissor, 1);

        nri::DrawIndexedDesc drawIndexedDesc = {};
        drawIndexedDesc.indexNum = static_cast<stl::uint32_t>(triangleMesh.indices.size());
        drawIndexedDesc.instanceNum = 1;

        rendererContext->CmdDrawIndexed(
          *commandBuffer,
          drawIndexedDesc
        );
      }

      rendererContext->CmdEndRendering(*commandBuffer);

      textureBarriers.before = textureBarriers.after;
      textureBarriers.after = {nri::AccessBits::NONE, nri::Layout::PRESENT, nri::StageBits::NONE};
      rendererContext->CmdBarrier(*commandBuffer, barrierDesc);
    }

    rendererContext->EndCommandBuffer(*commandBuffer);

    const stl::uint64_t nextFrameCount = frameCount + 1;
    {
      // Submit
      const stl::array textureAcquiredFences = {
        nri::FenceSubmitDesc{acquireSemaphore, 0, nri::StageBits::COLOR_ATTACHMENT},
      };

      const stl::array renderingFinishedFences = {
        nri::FenceSubmitDesc{swapChainPresentFrame.releaseSemaphore}
      };

      nri::QueueSubmitDesc queueSubmitDesc = {};
      queueSubmitDesc.waitFences = textureAcquiredFences.data();
      queueSubmitDesc.waitFenceNum = textureAcquiredFences.size();
      queueSubmitDesc.commandBuffers = &swapChainPresentFrame.commandBuffer;
      queueSubmitDesc.commandBufferNum = 1;
      queueSubmitDesc.signalFences = renderingFinishedFences.data();
      queueSubmitDesc.signalFenceNum = renderingFinishedFences.size();

      rendererContext->QueueSubmit(*graphicsQueue, queueSubmitDesc);
    }

    nri::Result presentResult = rendererContext->QueuePresent(*swapChain.swapChain, *swapChainPresentFrame.releaseSemaphore, 0);

    if (presentResult == nri::Result::OUT_OF_DATE) {
      // createSwapChain(viewport, width, height);
      return;
    }

    {
      // Signaling after "Present" improves D3D11 performance a bit
      nri::FenceSubmitDesc signalFence = {};
      signalFence.fence = frameFence;
      signalFence.value = nextFrameCount;

      nri::QueueSubmitDesc queueSubmitDesc = {};
      queueSubmitDesc.signalFences = &signalFence;
      queueSubmitDesc.signalFenceNum = 1;

      rendererContext->QueueSubmit(*graphicsQueue, queueSubmitDesc);
    }

    frameCount = nextFrameCount;
  }

  void GameViewportManager::createViewport(const stl::intrusive_shared_ptr<Application::GraphicsWindow> &window) const {
    if (swapChains.contains(&window))
      return;

    nri::SwapChainDesc swapChainDesc = {};
    swapChainDesc.width = window->getWidth();
    swapChainDesc.height = window->getHeight();
    swapChainDesc.format = window->getFormat();
    swapChainDesc.flags = nri::SwapChainBits::VSYNC;
    swapChainDesc.window = getNriWindow(window->getNativeWindow().get());
    swapChainDesc.queue = graphicsQueue;
    swapChainDesc.textureNum = framesInFlight;

    SwapChain &swapChain = swapChains.insert({&window, SwapChain()}).first->second;
    rendererContext->CreateSwapChain(rendererContext->getDevice(), swapChainDesc, swapChain.swapChain);

    stl::uint32_t textureCount = 0;
    nri::Texture *const *textures = rendererContext->GetSwapChainTextures(*swapChain.swapChain, textureCount);
    swapChain.images.resize(textureCount);

    const nri::Format format = rendererContext->GetTextureDesc(*textures[0]).format;

    // Creating swap chain
    {
      nri::Format depthFormat = nri::GetSupportedDepthFormat(*rendererContext, rendererContext->getDevice(), 24, false);
      for (stl::uint32_t i = 0; i < textureCount; ++i) {
        Frame &image = swapChain.images[i];
        image.texture = textures[i];

        {
          const nri::TextureViewDesc viewDesc = {
            image.texture, nri::TextureView::COLOR_ATTACHMENT, format
          };
          rendererContext->CreateTextureView(viewDesc, image.colorAttachment);

          nri::TextureDesc textureDesc = {};
          textureDesc.type = nri::TextureType::TEXTURE_2D;
          textureDesc.usage = nri::TextureUsageBits::DEPTH_STENCIL_ATTACHMENT;
          textureDesc.format = depthFormat;
          textureDesc.width = static_cast<nri::Dim_t>(window->getWidth());
          textureDesc.height = static_cast<nri::Dim_t>(window->getHeight());
          textureDesc.mipNum = 1;

          rendererContext->CreateTexture(rendererContext->getDevice(), textureDesc, image.depthTexture);
        }

        {
          constexpr nri::FenceDesc semaphoreDesc = {nri::SWAPCHAIN_SEMAPHORE};
          (rendererContext->CreateFence(rendererContext->getDevice(), semaphoreDesc, image.acquireSemaphore));
          (rendererContext->CreateFence(rendererContext->getDevice(), semaphoreDesc, image.releaseSemaphore));

          (rendererContext->CreateCommandAllocator(*graphicsQueue, image.commandAllocator));
          (rendererContext->CreateCommandBuffer(*image.commandAllocator, image.commandBuffer));
        }
      }
    }

    {
      /// Creating pipeline TEMPORARY
      nri::PipelineLayoutDesc layoutDesc = {};
      layoutDesc.shaderStages = nri::StageBits::VERTEX_SHADER | nri::StageBits::FRAGMENT_SHADER;
      (rendererContext->CreatePipelineLayout(rendererContext->getDevice(), layoutDesc, swapChain.pipelineLayout));

      const stl::vector<stl::byte> shaderBytecode = Core::FileSystem::readBytes(
        "resources/shaders/triangle.spv"
      );
      const nri::ShaderDesc shaders[] = {
        {nri::StageBits::VERTEX_SHADER, shaderBytecode.data(), shaderBytecode.size(), "vertexMain"},
        {nri::StageBits::FRAGMENT_SHADER, shaderBytecode.data(), shaderBytecode.size(), "fragmentMain"}
      };

      const nri::VertexAttributeDesc vertexAttribute = {
        {"POSITION", 0}, {0}, offsetof(Renderer::Vertex, position), nri::Format::RGB32_SFLOAT, 0
      };
      const nri::VertexStreamDesc vertexStream = {
        0, nri::VertexStreamStepRate::PER_VERTEX, sizeof(Renderer::Vertex)
      };
      const nri::VertexInputDesc vertexInput = {
        &vertexAttribute, 1, &vertexStream, 1
      };

      nri::GraphicsPipelineDesc pipelineDesc = {};
      pipelineDesc.pipelineLayout = swapChain.pipelineLayout;
      pipelineDesc.vertexInput = &vertexInput;
      pipelineDesc.inputAssembly.topology = nri::Topology::TRIANGLE_LIST;
      pipelineDesc.rasterization.fillMode = nri::FillMode::SOLID;
      pipelineDesc.rasterization.cullMode = nri::CullMode::NONE;

      nri::ColorAttachmentDesc colorDesc = {};
      colorDesc.format = format;
      colorDesc.colorWriteMask = nri::ColorWriteBits::RGBA;
      pipelineDesc.outputMerger.colors = &colorDesc;
      pipelineDesc.outputMerger.colorNum = 1;
      pipelineDesc.shaders = shaders;
      pipelineDesc.shaderNum = 2;

      (rendererContext->CreateGraphicsPipeline(rendererContext->getDevice(), pipelineDesc, swapChain.pipeline));
    }
  }
}
