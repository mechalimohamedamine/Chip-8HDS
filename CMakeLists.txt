cmake_minimum_required(VERSION 3.20)

project(Chip8 LANGUAGES C CXX)

include(FetchContent)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to an optimized build
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# ---- Optional: ccache for faster rebuilds ----
find_program(CCACHE ccache)
if(CCACHE)
    set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE})
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE})
endif()

# ---- GLFW options ----
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# ---- OpenAL Soft options ----
set(LIBTYPE STATIC CACHE STRING "" FORCE)      # static: no DLL to ship
set(ALSOFT_UTILS OFF CACHE BOOL "" FORCE)
set(ALSOFT_EXAMPLES OFF CACHE BOOL "" FORCE)
set(ALSOFT_TESTS OFF CACHE BOOL "" FORCE)
set(ALSOFT_INSTALL OFF CACHE BOOL "" FORCE)

if(WIN32)
    # Keep WASAPI, drop the rest to speed up the build
    set(ALSOFT_BACKEND_WINMM OFF CACHE BOOL "" FORCE)
    set(ALSOFT_BACKEND_DSOUND OFF CACHE BOOL "" FORCE)
    set(ALSOFT_BACKEND_WAVE OFF CACHE BOOL "" FORCE)
    set(ALSOFT_BACKEND_PORTAUDIO OFF CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    openal
    GIT_REPOSITORY https://github.com/kcat/openal-soft.git
    GIT_TAG 1.25.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw openal)

# ---- Your executable ----
file(GLOB MY_SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "src/*.c"
)

add_executable(Chip8 ${MY_SOURCES})

add_custom_command(TARGET Chip8 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/Assets/"
            "$<TARGET_FILE_DIR:Chip8>/Asset"
    COMMENT "Copying Asset folder next to Chip8.exe"
)

target_include_directories(Chip8 PRIVATE include)

target_link_libraries(Chip8 PRIVATE
    glfw
    OpenAL
)

# MinGW: bake the compiler runtime into the exe (no missing-DLL errors)
if(MINGW)
    target_link_options(Chip8 PRIVATE -static -static-libgcc -static-libstdc++)
endif()