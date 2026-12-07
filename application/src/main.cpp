#include <engine/events/application_events.hpp>
#include <engine/renderer/renderer_context.hpp>
#include <engine/graphics/graphics_application.hpp>
#include <engine/graphics/graphics_window.hpp>
#include <engine/game/game_viewport_manager.hpp>
#include <../../engine/runtime/stl/include/engine/stl/memory.hpp>
#include <engine/renderer/scene_renderer.hpp>
#include <engine/renderer/ui_renderer.hpp>
#include <engine/ecs/component_manager.hpp>
#include <engine/ecs/entity_manager.hpp>
#include <../../engine/runtime/stl/include/engine/stl/cstdint.hpp>

struct Velocity {
  int x, y;
};

using namespace Engine;

int main() {
  ECS::ComponentManager componentManager;

  stl::uint32_t velocityComponent = componentManager.registerType<Velocity>();

  ECS::EntityManager entityManager;

  ECS::Entity object = entityManager.create<Velocity>();

  // entityManager.get<Velocity>(object);


  // bool exitRequested = false;
  // Engine::Events::EventDispatcher eventDispatcher;
  // Engine::Events::EventDispatcher::listen<Engine::Events::ApplicationExitRequest>([&](const Engine::Events::ApplicationExitRequest &event) {
  //   exitRequested = true;
  // });
  //
  // const auto rendererContext = Engine::SharedPtr<Engine::Renderer::RendererContext>::create();
  // const auto sceneRenderer = Engine::SharedPtr<Engine::Renderer::SceneRenderer>::create(rendererContext);
  // const auto uiRenderer = Engine::SharedPtr<Engine::Renderer::UIRenderer>::create(rendererContext);
  //
  // const auto application = Engine::Application::GraphicsApplication(rendererContext);
  //
  // const auto viewportManager = Engine::Game::GameViewportManager(rendererContext);
  //
  // {
  //   Engine::Application::WindowOptions windowOptions = {};
  //   windowOptions.title = "Game";
  //   windowOptions.width  = 1920;
  //   windowOptions.height = 1080;
  //   windowOptions.focusWhenFirstShown = true;
  //   windowOptions.fullScreen = true;
  //   windowOptions.resizable = true;
  //
  //   const auto window = application.addWindow(Engine::SharedPtr<Engine::Application::GraphicsWindow>::create(windowOptions), true);
  //
  //   viewportManager.createViewport(window);
  //
  //   while (!exitRequested) {
  //     eventDispatcher.process();
  //     application.pollInputs();
  //     viewportManager.render(window);
  //   }
  // }

  return 0;
}
