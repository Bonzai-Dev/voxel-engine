add_engine_module(world)
target_link_libraries(engine-world
    PUBLIC engine-core engine-rhi
    PRIVATE engine-graphics engine-renderer SDL3::SDL3 engine-shaders
)
