import "../common/mesh.slang";

[shader("vertex")]
float4 vertexMain(Vertex vertex): SV_Position {
  return float4(vertex.position, 1.0);
}

[shader("fragment")]
float4 fragmentMain(): SV_Target {
  return float4(0.95, 0.35, 0.12, 1.0);
}