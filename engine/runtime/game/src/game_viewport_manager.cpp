#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <SDL3/SDL.h>

#include <core/filesystem.hpp>
#include <core/shared_pointer.hpp>

#include <graphics/graphics_window.hpp>
#include <renderer/renderer_context.hpp>
#include <game/game_viewport_manager.hpp>

#include "renderer/mesh.hpp"

namespace {
  const Engine::Renderer::Mesh cubeMesh {
    {
      // Front
      {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}},
      {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}},
      {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}},
      {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}},

      // Back
      {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
      {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}},
      {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}},
      {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}},

      // Right
      {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}},
      {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}},
      {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}},
      {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}},

      // Left
      {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
      {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}},
      {{-0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}},
      {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}},

      // Top
      {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}},
      {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}},
      {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}},
      {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}},

      // Bottom
      {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}},
      {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}},
      {{ 0.5f, -0.5f,  0.5f}, {1.0f, 1.0f}},
      {{-0.5f, -0.5f,  0.5f}, {0.0f, 1.0f}},
    },
    {
      0, 1, 2, 0, 2, 3,
      4, 5, 6, 4, 6, 7,
      8, 9, 10, 8, 10, 11,
      12, 13, 14, 12, 14, 15,
      16, 17, 18, 16, 18, 19,
      20, 21, 22, 20, 22, 23,
    },
    "cube"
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
      nriWindow.x11.window = static_cast<std::uint64_t>(SDL_GetNumberProperty(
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
    std::vector<Frame> images;
    uint32_t width = 0;
    uint32_t height = 0;
  };

  GameViewportManager::GameViewportManager(const SharedPtr<Renderer::RendererContext> &rendererContext):
    graphicsQueue(nullptr),
    frameFence(nullptr),
    rendererContext(rendererContext) {
    rendererContext->GetQueue(rendererContext->getDevice(), nri::QueueType::GRAPHICS, 0, graphicsQueue);
    (rendererContext->CreateFence(rendererContext->getDevice(), {}, frameFence));

    const uint64_t vertexDataSize = cubeMesh.vertices.size() * sizeof(Renderer::Vertex);
    const uint64_t indexDataSize = cubeMesh.indices.size() * sizeof(uint32_t);

    nri::BufferDesc bufferDesc = {};
    bufferDesc.size = vertexDataSize + indexDataSize;
    bufferDesc.usage = nri::BufferUsageBits::VERTEX | nri::BufferUsageBits::INDEX;

    const nri::Result createResult = rendererContext->CreateCommittedBuffer(
      rendererContext->getDevice(), nri::MemoryLocation::DEVICE, 0.0f, bufferDesc, geometryBuffer
    );
    if (createResult != nri::Result::SUCCESS)
      throw std::runtime_error("Failed to create geometry buffer");

    std::vector<uint8_t> geometryBufferData(vertexDataSize + indexDataSize);
    std::memcpy(geometryBufferData.data(), cubeMesh.indices.data(), indexDataSize);
    std::memcpy(geometryBufferData.data() + indexDataSize, cubeMesh.vertices.data(), vertexDataSize);

    nri::BufferUploadDesc bufferData = {};
    bufferData.buffer = geometryBuffer;
    bufferData.data = geometryBufferData.data();
    bufferData.after = {
      nri::AccessBits::INDEX_BUFFER | nri::AccessBits::VERTEX_BUFFER,
      nri::StageBits::INDEX_INPUT | nri::StageBits::VERTEX_SHADER
    };

    const nri::Result uploadResult = rendererContext->UploadData(
      *graphicsQueue, nullptr, 0, &bufferData, 1
    );
    if (uploadResult != nri::Result::SUCCESS) {
      rendererContext->DestroyBuffer(geometryBuffer);
      geometryBuffer = nullptr;
      throw std::runtime_error("Failed to upload geometry buffer");
    }
  }

  GameViewportManager::~GameViewportManager() {
    rendererContext->DestroyBuffer(geometryBuffer);
  }

  void GameViewportManager::render(const SharedPtr<Application::GraphicsWindow> &window) const {
    if (!swapChains.contains(&window))
      return;

    SwapChain &swapChain = swapChains.at(&window);
    uint32_t frameIndex = frameCount % swapChain.images.size();
    Frame &currentFrame = swapChain.images[frameIndex];
    nri::Fence *acquireSemaphore = currentFrame.acquireSemaphore;
    nri::CommandBuffer *commandBuffer = currentFrame.commandBuffer;

    {
      if (frameCount > swapChain.images.size())
        rendererContext->Wait(*frameFence, frameCount);

      nri::Result acquireResult = rendererContext->AcquireNextTexture(
        *swapChain.swapChain, *acquireSemaphore, frameIndex
      );

      if (acquireResult == nri::Result::OUT_OF_DATE) {
        // createSwapChain(viewport, width, height);
        return;
      }
      if (acquireResult == nri::Result::NOT_READY)
        return;
    }

    rendererContext->BeginCommandBuffer(*commandBuffer, nullptr);
    {
      nri::TextureBarrierDesc textureBarriers = {};
      textureBarriers.texture = currentFrame.texture;
      textureBarriers.after = {nri::AccessBits::COLOR_ATTACHMENT, nri::Layout::COLOR_ATTACHMENT};

      nri::BarrierDesc barrierDesc = {};
      barrierDesc.textureNum = 1;
      barrierDesc.textures = &textureBarriers;

      rendererContext->CmdBarrier(*commandBuffer, barrierDesc);

      nri::AttachmentDesc colorAttachment = {};
      colorAttachment.descriptor = currentFrame.colorAttachment;

      nri::AttachmentDesc depthAttachment = {};
      depthAttachment.descriptor = currentFrame.depthAttachment;

      nri::RenderingDesc renderingDesc = {};
      renderingDesc.colorNum = 1;
      renderingDesc.colors = &colorAttachment;
      renderingDesc.depth = depthAttachment;

      rendererContext->CmdBeginRendering(*commandBuffer, renderingDesc);
      {
        rendererContext->CmdSetPipelineLayout(*commandBuffer, nri::BindPoint::GRAPHICS, *swapChain.pipelineLayout);
        rendererContext->CmdSetPipeline(*commandBuffer, *swapChain.pipeline);

        const uint64_t indexDataSize = cubeMesh.indices.size() * sizeof(uint32_t);
        rendererContext->CmdSetIndexBuffer(
          *commandBuffer, *geometryBuffer, 0, nri::IndexType::UINT32
        );

        nri::VertexBufferDesc vertexBufferDesc = {};
        vertexBufferDesc.buffer = geometryBuffer;
        vertexBufferDesc.offset = indexDataSize;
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

        rendererContext->CmdDrawIndexed(
          *commandBuffer,
          {static_cast<uint32_t>(cubeMesh.indices.size()), 1, 0, 0, 0}
        );
      }
    }
    rendererContext->CmdEndRendering(*commandBuffer);
    rendererContext->EndCommandBuffer(*commandBuffer);

    const uint64_t nextFrameCount = frameCount + 1;
    {
      // Submit
      const std::array textureAcquiredFences = {
        nri::FenceSubmitDesc{acquireSemaphore, 0, nri::StageBits::COLOR_ATTACHMENT},
      };

      const std::array renderingFinishedFences = {
        nri::FenceSubmitDesc{currentFrame.releaseSemaphore}
      };

      nri::QueueSubmitDesc queueSubmitDesc = {};
      queueSubmitDesc.waitFences = textureAcquiredFences.data();
      queueSubmitDesc.waitFenceNum = textureAcquiredFences.size();
      queueSubmitDesc.commandBuffers = &currentFrame.commandBuffer;
      queueSubmitDesc.commandBufferNum = 1;
      queueSubmitDesc.signalFences = renderingFinishedFences.data();
      queueSubmitDesc.signalFenceNum = renderingFinishedFences.size();

      rendererContext->QueueSubmit(*graphicsQueue, queueSubmitDesc);
    }

    rendererContext->QueuePresent(*swapChain.swapChain, *currentFrame.releaseSemaphore, 0);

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

  void GameViewportManager::createViewport(const SharedPtr<Application::GraphicsWindow> &window) const {
    if (swapChains.contains(&window))
      return;

    nri::SwapChainDesc swapChainDesc = {};
    swapChainDesc.width = window->getWidth();
    swapChainDesc.height = window->getHeight();
    swapChainDesc.format = window->getFormat();
    swapChainDesc.flags = nri::SwapChainBits::VSYNC;
    swapChainDesc.window = getNriWindow(window->getNativeWindow().get());
    swapChainDesc.queue = graphicsQueue;
    swapChainDesc.textureNum = 3;

    SwapChain &swapChain = swapChains.insert({&window, SwapChain()}).first->second;
    rendererContext->CreateSwapChain(rendererContext->getDevice(), swapChainDesc, swapChain.swapChain);

    uint32_t textureCount = 0;
    nri::Texture *const *textures = rendererContext->GetSwapChainTextures(*swapChain.swapChain, textureCount);
    swapChain.images.resize(textureCount);

    const nri::Format format = rendererContext->GetTextureDesc(*textures[0]).format;

    // Creating resources
    {
      nri::Format depthFormat = nri::GetSupportedDepthFormat(*rendererContext, rendererContext->getDevice(), 24, false);
      for (uint32_t i = 0; i < textureCount; ++i) {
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

      const std::vector<uint8_t> vertexBytecode = Core::FileSystem::readBytes(
        "resources/shaders/triangle_vertex.spv"
      );
      const std::vector<uint8_t> fragmentBytecode = Core::FileSystem::readBytes(
        "resources/shaders/triangle_fragment.spv"
      );
      const nri::ShaderDesc shaders[] = {
        {nri::StageBits::VERTEX_SHADER, vertexBytecode.data(), vertexBytecode.size(), "main"},
        {nri::StageBits::FRAGMENT_SHADER, fragmentBytecode.data(), fragmentBytecode.size(), "main"}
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
      pipelineDesc.rasterization.fillMode = nri::FillMode::WIREFRAME;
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
