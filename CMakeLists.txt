cmake_minimum_required(VERSION 3.16)
project(eskimo CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

set(OpenGL_GL_PREFERENCE LEGACY)   # libGL exports the ARB multitexture entry points
find_package(SDL3 REQUIRED CONFIG)
find_package(OpenGL REQUIRED)
find_package(JPEG REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(MPG123 REQUIRED IMPORTED_TARGET libmpg123)

add_executable(eskimo
  ASELoaderC.cpp CameraC.cpp ColorC.cpp DecomposeAffineC.cpp FishC.cpp
  FishMeshC.cpp FishingContextC.cpp FishingLineC.cpp FishingPondC.cpp
  FishingRodC.cpp FontC.cpp GLWindowC.cpp LightC.cpp Matrix3C.cpp MeshC.cpp
  QuatC.cpp SceneC.cpp ScenegraphItemI.cpp SplineCurveC.cpp TextureC.cpp
  Vector2C.cpp Vector3C.cpp WaterC.cpp fisupeli.cpp glenxtensions.cpp
  Platform.cpp Sound.cpp)

option(ESKIMO_DEBUG_OUTPUT "Print debug messages to stderr" OFF)
if(ESKIMO_DEBUG_OUTPUT)
  target_compile_definitions(eskimo PRIVATE ESKIMO_DEBUG_OUTPUT)
endif()

target_link_libraries(eskimo PRIVATE SDL3::SDL3 OpenGL::GL OpenGL::GLU JPEG::JPEG PkgConfig::MPG123)

# Run from the source dir so the game finds its data (it also chdirs to the
# executable dir if that contains levels/).
set_target_properties(eskimo PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
