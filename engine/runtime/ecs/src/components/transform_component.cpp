#include <engine/ecs/components/transform_component.hpp>

namespace Engine::ECS {
  Math::float3 TransformComponent::position() const {
    return componentPosition;
  }

  void TransformComponent::position(Math::float3 position) {
    componentPosition = position;
  }
}
