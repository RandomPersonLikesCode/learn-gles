cmake_minimum_required(VERSION "3.24")
project("gles" VERSION "0.0.1" LANGUAGES CXX)

include("FetchContent")

add_link_options("-Wl,--as-needed")

set(CMAKE_CXX_STANDARD "20")
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "${CMAKE_SHARED_LINKER_FLAGS_RELEASE} -s")
set(CMAKE_COLOR_DIAGNOSTICS ON)

set(FETCHCONTENT_QUIET FALSE)

FetchContent_Declare("sdl3"
  GIT_REPOSITORY "https://github.com/libsdl-org/SDL"
  GIT_TAG "release-3.4.22"

  GIT_SHALLOW TRUE
  GIT_PROGRESS TRUE
)

FetchContent_Declare("glm"
  GIT_REPOSITORY "https://github.com/g-truc/glm"
  GIT_TAG "1.0.3"

  GIT_SHALLOW TRUE
  GIT_PROGRESS TRUE
)

find_library("android" "android")
find_library("egl" "EGL")
find_library("gles" "GLESv3")
find_library("log" "log")

set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)

set(SDL_ANDROID_JAR TRUE CACHE BOOL "" FORCE)
set(SDL_TESTS FALSE CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY FALSE CACHE BOOL "" FORCE)

set(SDL_SHARED FALSE CACHE BOOL "" FORCE)
set(SDL_STATIC TRUE CACHE BOOL "" FORCE)

FetchContent_MakeAvailable("sdl3")
FetchContent_MakeAvailable("glm")

add_subdirectory("app/src")
