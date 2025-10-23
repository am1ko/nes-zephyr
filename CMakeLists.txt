cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr)
project(nes LANGUAGES C CXX)

add_subdirectory(modules/nes/libnes)
target_link_libraries(libnes PUBLIC zephyr_interface)

target_sources(app
    PRIVATE
    src/main.c
    src/emu_c_api.cpp
    src/zephyr_renderer.cpp
    src/controller.cpp
    )

target_link_libraries(app
    PRIVATE
    libnes)
