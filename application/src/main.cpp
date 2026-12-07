#include <engine/events/application_events.hpp>
#include <engine/renderer/renderer_context.hpp>
#include <engine/graphics/graphics_application.hpp>
#include <engine/graphics/graphics_window.hpp>
#include <engine/game/game_viewport_manager.hpp>
#include <engine/stl/memory.hpp>
#include <engine/renderer/scene_renderer.hpp>
#include <engine/renderer/ui_renderer.hpp>
// #include <engine/ecs/component_manager.hpp>
// #include <engine/ecs/entity_manager.hpp>
#include <engine/stl/cstdint.hpp>
#include <engine/ecs/registry.hpp>

struct Velocity {
  int x, y;
};

using namespace Engine;

int main() {
  // ECS::Registry registry;
  // ECS::entity_type entity = registry.create();

  // ECS::ComponentManager componentManager;
  //
  // stl::uint32_t velocityComponent = componentManager.registerType<Velocity>();
  //
  // ECS::EntityManager entityManager;
  //
  // ECS::Entity object = entityManager.create<Velocity>();

  // entityManager.get<Velocity>(object);


  // bool exitRequested = false;
  // Engine::Events::EventDispatcher eventDispatcher;
  // Engine::Events::EventDispatcher::listen<Engine::Events::ApplicationExitRequest>([&](const Engine::Events::ApplicationExitRequest &event) {
  //   exitRequested = true;
  // });
  //
  // const auto rendererContext = Engine::stl::intrusive_shared_ptr<Engine::Renderer::RendererContext>::create();
  // const auto sceneRenderer = Engine::stl::intrusive_shared_ptr<Engine::Renderer::SceneRenderer>::create(rendererContext);
  // const auto uiRenderer = Engine::stl::intrusive_shared_ptr<Engine::Renderer::UIRenderer>::create(rendererContext);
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
  //   const auto window = application.addWindow(Engine::stl::intrusive_shared_ptr<Engine::Application::GraphicsWindow>::create(windowOptions), true);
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
