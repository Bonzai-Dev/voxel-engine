struct Camera {
  float4x4 invertedProjection;
  float4x4 projection;

  float4x4 view;
  float4x4 invertedView;

  float4 position;
};