add_engine_module(renderer)
target_link_libraries(engine-renderer PUBLIC engine-core engine-math engine-rhi)

add_shader_target(shaders/triangle_vertex.slang "${${CMAKE_PROJECT_NAME}_SHADERS_DIRECTORY}" engine-shaders)
add_shader_target(shaders/triangle_fragment.slang "${${CMAKE_PROJECT_NAME}_SHADERS_DIRECTORY}" engine-shaders)
