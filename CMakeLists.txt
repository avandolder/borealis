cmake_minimum_required(VERSION 3.28)
project(
  borealis
  LANGUAGES CXX C
  VERSION 0.1.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

include(FetchContent)

find_package(absl 20240116.2 QUIET)
if(NOT absl_FOUND)
  set(ABSL_PROPAGATE_CXX_STD OFF)
  FetchContent_Declare(
    absl
    GIT_REPOSITORY "https://github.com/abseil/abseil-cpp"
    GIT_TAG 20240116.2)
  FetchContent_MakeAvailable(absl)
endif()

find_package(raylib 5.0.0 QUIET)
if(NOT raylib_FOUND)
  FetchContent_Declare(
    raylib
    GIT_REPOSITORY "https://github.com/raysan5/raylib"
    GIT_TAG 5.0)
  FetchContent_MakeAvailable(raylib)
endif()

find_package(raylib_cpp 5.0.1 QUIET)
if(NOT raylib_cpp_FOUND)
  FetchContent_Declare(
    raylib_cpp
    GIT_REPOSITORY "https://github.com/RobLoach/raylib-cpp.git"
    GIT_TAG v5.0.1)
  FetchContent_MakeAvailable(raylib_cpp)
endif()

find_package(flecs 4.0.0 QUIET)
if(NOT flecs_FOUND)
  FetchContent_Declare(
    flecs
    GIT_REPOSITORY "https://github.com/SanderMertens/flecs"
    GIT_TAG v4.0.0)
  FetchContent_MakeAvailable(flecs)
endif()

find_package(tmxlite 1.4.4 QUIET)
if(NOT tmxlite_FOUND)
  FetchContent_Declare(
    tmxlite
    GIT_REPOSITORY "https://github.com/fallahn/tmxlite"
    GIT_TAG v1.4.4)
  FetchContent_MakeAvailable(tmxlite)
  add_subdirectory(${tmxlite_SOURCE_DIR}/tmxlite ${tmxlite_BINARY_DIR}/tmxlite)
endif()

find_package(sol2 4.0.0 QUIET)
if(NOT sol2_FOUND)
  set(SOL2_LUA_VERSION "LuaJIT")
  set(SOL2_BUILD_LUA FALSE)
  set(SOL2_ENABLE_INSTALL FALSE)
  FetchContent_Declare(
    sol2
    GIT_REPOSITORY "https://github.com/ThePhD/sol2"
    GIT_TAG v4.0.0-alpha
  )
  FetchContent_MakeAvailable(sol2)
endif()

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.hpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE
  raylib raylib_cpp tmxlite
  flecs::flecs_static absl::flags absl::flags_parse
  sol2::sol2)

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic)

target_include_directories(${PROJECT_NAME}
                           PUBLIC ${tmxlite_SOURCE_DIR}/tmxlite/include)

if(CMAKE_BUILD_TYPE STREQUAL Debug)
  target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG)
endif()
