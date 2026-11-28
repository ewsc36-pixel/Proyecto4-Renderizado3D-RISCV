idf_component_register(
    SRCS
        "app_main.c"
        "oled_ssd1306.c"
        "renderer_display.c"
        "test_display.c"
    INCLUDE_DIRS "."
    REQUIRES ulp driver
)

set(ulp_sources
    "${CMAKE_CURRENT_SOURCE_DIR}/../ulp/ulp_bridge.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../ulp/geometry_fixed.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../ulp/math_ops.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../ulp/ulp_math.S"
)

ulp_embed_binary(
    ulp_bridge
    "${ulp_sources}"
    "app_main.c"
)
