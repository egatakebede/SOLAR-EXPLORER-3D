cmake_minimum_required(VERSION 3.16)
project(SolarExplorer3D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# --- GLFW (window, input, OpenGL context) ---
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
# Linux: X11 only by default (it also runs on Wayland desktops through XWayland).
# Turn this on with -DSOLAR_WAYLAND=ON if wayland-scanner and libwayland-dev are installed.
option(SOLAR_WAYLAND "Build GLFW with native Wayland support (Linux)" OFF)
set(GLFW_BUILD_WAYLAND ${SOLAR_WAYLAND} CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.4
  GIT_SHALLOW TRUE)

# --- GLM (vector and matrix math) ---
FetchContent_Declare(glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG 1.0.1
  GIT_SHALLOW TRUE)

# --- Dear ImGui (immediate-mode interface) ---
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.91.8
  GIT_SHALLOW TRUE)

FetchContent_Declare(stb
  GIT_REPOSITORY https://github.com/nothings/stb.git
  GIT_TAG 6b5799bae8a1fe3792691ef4b72ae26434c3e799
  GIT_SHALLOW FALSE)

FetchContent_MakeAvailable(glfw glm imgui stb)

# --- GLAD (OpenGL function loader, generated once and committed) ---
add_library(glad STATIC third_party/glad/src/gl.c)
target_include_directories(glad PUBLIC third_party/glad/include)

# Dear ImGui has no build system requirement; compile its core and backends directly.
add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw glad)

# --- The application ---
add_executable(SolarExplorer3D
  src/main.cpp
  src/Camera.cpp
  src/Shader.cpp
  src/Mesh.cpp
  src/SolarSystem.cpp
  src/Comet.cpp
  src/TextureManager.cpp
  src/Screenshot.cpp
  src/Renderer.cpp
  src/UI.cpp)

target_include_directories(SolarExplorer3D PRIVATE include ${stb_SOURCE_DIR})
target_link_libraries(SolarExplorer3D PRIVATE glfw glad imgui glm::glm)

# Assets are found next to the program, or in the source folder while developing.
target_compile_definitions(SolarExplorer3D PRIVATE
  SOLAR_ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")

add_custom_command(TARGET SolarExplorer3D POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:SolarExplorer3D>/assets)

if(MSVC)
  target_compile_options(SolarExplorer3D PRIVATE /W3)
else()
  target_compile_options(SolarExplorer3D PRIVATE -Wall -Wextra)
endif()
