#pragma once
#include <engine/math/math.hpp>

namespace Engine::ECS {
  class TransformComponent {
    public:
      Math::float3 position() const;

      void position(Math::float3 position);

    private:
      Math::float3 componentPosition;
      Math::Quatf componentRotation;
      Math::float3 componentScale;
      Math::float4x4 componentTransform;
  };
}