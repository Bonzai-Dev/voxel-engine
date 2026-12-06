#pragma once
#include <engine/math/math.hpp>

namespace Engine::World {
  class Camera {
    public:
      Camera();

      ~Camera();

    private:
      Math::float4x4 projection;
      Math::float4x4 invertedProjection;

      Math::float4x4 view;
      Math::float4x4 invertedView;

      Math::float4 position;
  };
}