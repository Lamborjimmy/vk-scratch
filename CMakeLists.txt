cmake_minimum_required(VERSION 3.21)
project(vk_scratch LANGUAGES CXX)

# All three come with the Vulkan SDK.
find_package(Vulkan REQUIRED)
find_package(SDL2 CONFIG REQUIRED HINTS "$ENV{VULKAN_SDK}/cmake")
# GLM is header-only and sits in the SDK's Include folder, next to the Vulkan headers.

add_executable(vk_scratch main.cpp)
target_compile_features(vk_scratch PRIVATE cxx_std_20)

# Vulkan's depth range is 0..1 (OpenGL's is -1..1).
target_compile_definitions(vk_scratch PRIVATE GLM_FORCE_DEPTH_ZERO_TO_ONE)

target_link_libraries(vk_scratch PRIVATE Vulkan::Vulkan SDL2::SDL2main SDL2::SDL2)

if(MSVC)
    target_compile_options(vk_scratch PRIVATE /W4)
endif()

# Put SDL2.dll next to the exe so it can start.
if(WIN32)
    add_custom_command(TARGET vk_scratch POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:vk_scratch> $<TARGET_FILE_DIR:vk_scratch>
        COMMAND_EXPAND_LISTS)
endif()
