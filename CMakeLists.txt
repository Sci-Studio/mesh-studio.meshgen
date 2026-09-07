cmake_minimum_required(VERSION 3.14)
project(MeshGen)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MESHGEN_ENABLE_TESTING "Enable testing" ON)
option(MESHGEN_ENABLE_SANITIZERS "Enable Address/Undefined/Leak sanitizers" OFF)

if(MESHGEN_ENABLE_SANITIZERS)
  add_compile_options(
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
    -g
  )

  add_link_options(
    -fsanitize=address,undefined
  )
endif() 

if(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    add_compile_options(
        -fno-omit-frame-pointer
    )
endif()

add_subdirectory(third_party)

# Shared library -> libMeshGen.so
add_library(MeshGen SHARED
  src/MeshGen.cpp
  src/Delaunay.cpp
  src/geometry/Predicates.cpp
  src/geometry/Arc.cpp
  src/geometry/Circle.cpp
  src/geometry/Spline.cpp
  src/geometry/GeometryUtils.cpp
  src/geometry/Mesh.cpp
  src/file-writer/SvgFileWriter.cpp
  src/parser/DxfParser.cpp
  src/parser/OffParser.cpp
)

target_include_directories(MeshGen
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# CLI executable that links against the shared library
add_executable(MeshGenCLI src/Main.cpp)
add_executable(MeshGenTests
  tests/TestDxfParser.cpp
)

target_link_libraries(MeshGen PRIVATE quill::quill)
target_link_libraries(MeshGenCLI
 PRIVATE
 MeshGen
 quill::quill)
target_link_libraries(MeshGenTests
  PRIVATE
    MeshGen
    GTest::gtest_main
    quill::quill
)

include(GoogleTest)
gtest_discover_tests(MeshGenTests)
