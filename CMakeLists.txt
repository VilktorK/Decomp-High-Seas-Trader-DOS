# Portable build of High Seas Trader. The DOS build is made with Watcom 9.5b (see tools/), not here.
# CMakePresets.json names the systems: cmake --preset linux, then cmake --build --preset linux.
cmake_minimum_required(VERSION 3.21)
# The version of the modern game. The programs, the files of a release and its tag take it from here (AGENTS.md, "Version").
project(HighSeasTrader VERSION 1.0 LANGUAGES C)

option(HST_HEADLESS "Build without a window or sound device (src/platform/headless instead of src/platform/sdl)" OFF)
set(HST_ALL_MODS "display;text;audio")
if(HST_HEADLESS)
    set(HST_ALL_MODS "")
endif()
set(HST_MODS "${HST_ALL_MODS}" CACHE STRING "The folders of mods/ to build in. Empty: the game without mods")
if(HST_MODS AND NOT HST_HEADLESS)
    enable_language(CXX)
endif()

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
# No folder of the builder in the program.
add_compile_options("$<$<NOT:$<COMPILE_LANGUAGE:RC>>:-ffile-prefix-map=${CMAKE_SOURCE_DIR}/=>")

# Floating point has to match Watcom's code for the x87, which computes float expressions in double and rounds only when it
# stores: no fused multiply-add, and a compiler that does the same (FLT_EVAL_METHOD 1 or 2). GCC can do that on x86, with
# the x87 unit, whose precision main.c sets to double as Watcom's runtime does. Clang can do it on every processor.
if(CMAKE_C_COMPILER_ID MATCHES "Clang$")
    set(HST_FP_OPTIONS -ffp-contract=off -ffp-eval-method=double)
elseif(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    # The game sources are GNU C, where GCC otherwise rounds to float when it likes.
    set(HST_FP_OPTIONS -ffp-contract=off -fexcess-precision=standard)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(i[3-6]86|x86|x86_64|AMD64|amd64)$")
        list(APPEND HST_FP_OPTIONS -mfpmath=387)
    endif()
else()
    message(FATAL_ERROR "High Seas Trader builds only with Clang or GCC: set CMAKE_C_COMPILER to clang or gcc.")
endif()
include(CheckCSourceCompiles)
string(JOIN " " CMAKE_REQUIRED_FLAGS -std=gnu99 ${HST_FP_OPTIONS})
set(CMAKE_REQUIRED_QUIET ON)
check_c_source_compiles("#include <float.h>
typedef char Check[FLT_EVAL_METHOD == 1 || FLT_EVAL_METHOD == 2 ? 1 : -1]; int main(void) { return 0; }" HST_FLOAT_IN_DOUBLE)
unset(CMAKE_REQUIRED_FLAGS)
if(NOT HST_FLOAT_IN_DOUBLE)
    message(FATAL_ERROR "${CMAKE_C_COMPILER} computes float expressions in float on ${CMAKE_SYSTEM_PROCESSOR}, so ships would "
        "sail and shoot differently than in the original. Set CMAKE_C_COMPILER to Clang 16 or newer.")
endif()

# Sources: every .c file of these folders, except the DOS folders and the platform that is not built.
set(HST_SOURCE_DIRS src/game src/library src/miles src/platform src/sound third_party/nuked-opl3)
set(HST_SOURCES)
foreach(dir IN LISTS HST_SOURCE_DIRS)
    file(GLOB_RECURSE found RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS "${dir}/*.c")
    list(APPEND HST_SOURCES ${found})
endforeach()
# dos/ holds assembly and DOS-only code; try/ holds trial files of the matching work.
list(FILTER HST_SOURCES EXCLUDE REGEX "(^|/)(dos|try)/")
if(HST_HEADLESS)
    list(FILTER HST_SOURCES EXCLUDE REGEX "(^|/)sdl/")
else()
    list(FILTER HST_SOURCES EXCLUDE REGEX "(^|/)headless/")
endif()
if(NOT HST_SOURCES)
    message(FATAL_ERROR "No sources found in ${HST_SOURCE_DIRS}.")
endif()

# SDL2: the system package if CMake finds it, else the release below, built as a static library.
if(NOT HST_HEADLESS)
    find_package(SDL2 CONFIG QUIET)
    if(NOT TARGET SDL2::SDL2 AND NOT TARGET SDL2::SDL2-static)
        include(FetchContent)
        set(SDL_SHARED OFF CACHE BOOL "Build SDL as a shared library")
        set(SDL_STATIC ON CACHE BOOL "Build SDL as a static library")
        set(SDL_TEST OFF CACHE BOOL "Build the SDL test programs")
        FetchContent_Declare(SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-2.32.10
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(SDL2)
    endif()
    if(TARGET SDL2::SDL2)
        set(HST_SDL_LIBRARY SDL2::SDL2)
    else()
        set(HST_SDL_LIBRARY SDL2::SDL2-static)
    endif()
endif()

add_executable(hst ${HST_SOURCES})
target_include_directories(hst PRIVATE src src/include src/platform third_party/nuked-opl3)
# char is signed on every processor; ARM compilers make it unsigned by default.
target_compile_options(hst PRIVATE ${HST_FP_OPTIONS} -fsigned-char)
set_property(SOURCE src/platform/port/main.c PROPERTY COMPILE_DEFINITIONS "HST_VERSION=\"${PROJECT_VERSION}\"")

# The game, library and Miles sources are the ones the DOS build compiles. compat.h gives them the Watcom keywords,
# calls and structure packing; char is signed in the game and unsigned in the Miles library, as in the DOS build;
# integers wrap, and globals.c makes some globals views of others, which an optimizer that assumes separate objects
# would break. Local variables start as 0: the game reads some that it never set, and their bytes would be parts of
# addresses, which change on each start (the price in ShowArtOffer).
set(HST_GAME_SOURCES ${HST_SOURCES})
list(FILTER HST_GAME_SOURCES INCLUDE REGEX "^src/(game|library|miles)/|^src/platform/port/miles_")
set(HST_WATCOM_OPTIONS -O0 -fwrapv -fno-strict-aliasing -ftrivial-auto-var-init=zero -w
    -include ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/port/compat.h)
# The original passes pointers of other types, which newer GCC and Clang refuse by default.
list(APPEND HST_WATCOM_OPTIONS -Wno-incompatible-pointer-types)
if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    list(APPEND HST_WATCOM_OPTIONS -Wno-incompatible-function-pointer-types)
endif()
foreach(source IN LISTS HST_GAME_SOURCES)
    if(source MATCHES "^src/miles/|^src/platform/port/miles_")
        set(pack 4)
        set(char_sign -funsigned-char)
    else()
        set(pack 1)
        set(char_sign -fsigned-char)
    endif()
    set_property(SOURCE ${source} PROPERTY COMPILE_OPTIONS
        ${HST_WATCOM_OPTIONS} ${char_sign} -I${CMAKE_CURRENT_SOURCE_DIR}/src/platform/port/compat -DHST_PACK=${pack})
endforeach()
set_property(SOURCE src/platform/port/globals.c PROPERTY COMPILE_OPTIONS
    ${HST_WATCOM_OPTIONS} -fsigned-char -I${CMAKE_CURRENT_SOURCE_DIR}/src/platform/port/compat -DHST_PACK=1)
if(HST_HEADLESS)
    target_compile_definitions(hst PRIVATE HST_HEADLESS)
endif()
set_target_properties(hst PROPERTIES C_EXTENSIONS ON)
if(NOT HST_HEADLESS)
    target_link_libraries(hst PRIVATE ${HST_SDL_LIBRARY})
    if(WIN32)
        target_sources(hst PRIVATE src/platform/sdl/windows.rc)
        set_property(SOURCE src/platform/sdl/windows.rc PROPERTY COMPILE_DEFINITIONS
            HST_VERSION_MAJOR=${PROJECT_VERSION_MAJOR} HST_VERSION_MINOR=${PROJECT_VERSION_MINOR})
    endif()
endif()
if(HST_MODS)
    add_subdirectory(mods)
endif()
if(UNIX)
    target_link_libraries(hst PRIVATE m)
endif()
