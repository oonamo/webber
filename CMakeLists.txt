cmake_minimum_required(VERSION 3.16)
project(Webber CXX)
set(CMAKE_CXX_STANDARD 20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
    argparse
    GIT_REPOSITORY https://github.com/p-ranav/argparse.git
)
# FetchContent_Declare(
#     tomlplusplus
#     GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
#     GIT_TAG        v3.4.0
# )
FetchContent_MakeAvailable(argparse)

include_directories(${CMAKE_SOURCE_DIR}/lib/raylib/include/)
link_directories(${CMAKE_SOURCE_DIR}/lib/raylib/lib/)

add_executable(Webber
  src/main.cpp
  src/layout.cpp
  src/motions.cpp
  src/state.cpp
  src/config.cpp
  src/parser/parser.cpp
)

# target_link_libraries(Webber raylib opengl32 gdi32 winmm argparse tomlplusplus::tomlplusplus)
target_link_libraries(Webber raylib opengl32 gdi32 winmm argparse)
