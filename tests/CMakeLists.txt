include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.7.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(raytracer_tests
  test_helpers.cpp
  colour/test_colour.cpp
  geometry/test_ray.cpp
  geometry/test_sphere.cpp
  math/vector/vector_test.cpp
  render/test_camera.cpp
  render/test_trace.cpp
  image/test_image.cpp
  output/test_png_saver.cpp
  output/test_jpeg_saver.cpp
  material/test_material.cpp
  geometry/test_plane.cpp
  geometry/test_triangle.cpp
  scene/test_scene.cpp
)
target_include_directories(raytracer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings lodepng Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(raytracer_tests)
