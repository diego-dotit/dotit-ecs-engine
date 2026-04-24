cmake_minimum_required(VERSION 3.20)
project(EcsGame VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Jolt CONFIG REQUIRED)

file(GLOB_RECURSE ENGINE_SOURCES "src/*.cpp")

add_executable(EcsGame ${ENGINE_SOURCES})

target_include_directories(EcsGame PRIVATE src)

target_link_libraries(EcsGame PRIVATE
    raylib
    glfw
    glm::glm
    imgui::imgui
    box2d::box2d
    spdlog::spdlog
    nlohmann_json::nlohmann_json
    Jolt::Jolt
)

if(APPLE)
    target_link_libraries(EcsGame PRIVATE
        "-framework OpenGL" "-framework Cocoa"
        "-framework IOKit" "-framework CoreVideo")
elseif(WIN32)
    target_link_libraries(EcsGame PRIVATE opengl32 gdi32 winmm)
elseif(UNIX)
    target_link_libraries(EcsGame PRIVATE GL m pthread dl rt X11)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")                                                                                            
    target_compile_options(EcsGame PRIVATE -fsanitize=address -g)
    target_link_options(EcsGame PRIVATE -fsanitize=address)                                                                    
endif()

add_custom_command(TARGET EcsGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:EcsGame>/assets)