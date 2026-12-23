file(GLOB_RECURSE SOURCES Source/*.c)
tactility_component_register(
    SRCS ${SOURCES}
    REQUIRES lvgl-module lvgl-window-manager-module
)
