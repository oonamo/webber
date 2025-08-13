cmake_minimum_required(VERSION 3.16)
project(Webber C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${CMAKE_SOURCE_DIR}/lib/raylib/include/)
link_directories(${CMAKE_SOURCE_DIR}/lib/raylib/lib/)

add_executable(Webber
  src/main.c
  src/stringer.c
  src/keyboard.c
)

target_link_libraries(Webber raylib opengl32 gdi32 winmm)
