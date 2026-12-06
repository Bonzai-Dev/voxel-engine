#pragma once
#include <string>
#include <vector>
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
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    std::string name;
  };
}