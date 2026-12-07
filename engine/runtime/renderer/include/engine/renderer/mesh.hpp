#pragma once
#include <../../../../stl/include/engine/stl/cstdint.hpp>
#include <../../../../stl/include/engine/stl/string.hpp>
#include <../../../../stl/include/engine/stl/vector.hpp>
#include <engine/math/math.hpp>

namespace Engine::Renderer {
  struct Vertex {
    Math::float3 position;
    Math::float2 uv;
    Math::float3 normal;
    Math::float4 tangent;
    Math::float4 color;
  };

  struct Mesh {
    stl::vector<Vertex> vertices;
    stl::vector<stl::uint32_t> indices;

    stl::string name;
  };
}