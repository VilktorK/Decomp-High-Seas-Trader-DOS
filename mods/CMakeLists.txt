# Builds the mods that HST_MODS names into the program hst. Each is a folder here with a mod.cmake, which sets
#
#   MOD_SOURCES        C and C++ of the window side, with SDL2 and Dear ImGui
#   MOD_GAME_SOURCES   C that sees the game's headers and is compiled as a file of the game
#   MOD_HOOKS          <source file>:<function>. The function of that file gets the name HstOriginal_<function>, and the
#                      mod defines <function> in its place. It holds for calls from other files only.
#   MOD_FONTS          TrueType files that become byte arrays of the program: <file name>=<array name>
#
# The headless build has no window side: it takes only MOD_GAME_SOURCES and MOD_HOOKS.
set(window_sources core/core.cpp core/setup.cpp core/settings.c)
set(fonts core/fonts/FiraSansCondensed-Medium.ttf=g_barFont)
set(game_sources)
set(list_text)
foreach(mod IN LISTS HST_MODS)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${mod}/mod.cmake")
        message(FATAL_ERROR "HST_MODS names ${mod}, and there is no mods/${mod}/mod.cmake.")
    endif()
    foreach(variable MOD_SOURCES MOD_GAME_SOURCES MOD_HOOKS MOD_FONTS)
        set(${variable})
    endforeach()
    include(${mod}/mod.cmake)
    list(TRANSFORM MOD_SOURCES PREPEND "${mod}/")
    list(TRANSFORM MOD_GAME_SOURCES PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/${mod}/")
    list(TRANSFORM MOD_FONTS PREPEND "${mod}/")
    list(APPEND window_sources ${MOD_SOURCES})
    list(APPEND fonts ${MOD_FONTS})
    list(APPEND game_sources ${MOD_GAME_SOURCES})
    string(APPEND list_text "MOD(${mod})\n")
    foreach(hook IN LISTS MOD_HOOKS)
        string(REPLACE ":" ";" hook "${hook}")
        list(GET hook 0 file)
        list(GET hook 1 function)
        set_property(SOURCE "${PROJECT_SOURCE_DIR}/${file}" TARGET_DIRECTORY hst
            APPEND PROPERTY COMPILE_DEFINITIONS "${function}=HstOriginal_${function}")
    endforeach()
endforeach()

if(game_sources)
    target_sources(hst PRIVATE ${game_sources})
    set_property(SOURCE ${game_sources} TARGET_DIRECTORY hst PROPERTY COMPILE_OPTIONS ${HST_WATCOM_OPTIONS} -fsigned-char
        "-I${PROJECT_SOURCE_DIR}/src/platform/port/compat" -DHST_PACK=1)
endif()
if(HST_HEADLESS)
    return()
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(imgui "${PROJECT_SOURCE_DIR}/third_party/imgui")
file(GLOB imgui_sources CONFIGURE_DEPENDS "${imgui}/*.cpp" "${imgui}/backends/*.cpp")

file(CONFIGURE OUTPUT mods_list.h CONTENT "${list_text}")
set(fonts_text)
foreach(font IN LISTS fonts)
    string(REPLACE "=" ";" font "${font}")
    list(GET font 0 file)
    list(GET font 1 name)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
    file(READ "${file}" bytes HEX)
    string(REGEX REPLACE "(..)" "0x\\1," bytes "${bytes}")
    string(APPEND fonts_text "extern const unsigned char ${name}[];\nextern const int ${name}Size;\n"
        "const unsigned char ${name}[] = {${bytes}};\nconst int ${name}Size = (int)sizeof ${name};\n")
endforeach()
file(CONFIGURE OUTPUT fonts.c CONTENT "${fonts_text}")

add_library(hst_mods STATIC ${window_sources} ${imgui_sources} "${CMAKE_CURRENT_BINARY_DIR}/fonts.c")
target_include_directories(hst_mods PRIVATE . "${CMAKE_CURRENT_BINARY_DIR}" "${PROJECT_SOURCE_DIR}/src/platform/sdl"
    "${PROJECT_SOURCE_DIR}/src/platform" "${PROJECT_SOURCE_DIR}/src" "${imgui}" "${imgui}/backends"
    "${PROJECT_SOURCE_DIR}/third_party/tinysoundfont")
target_compile_definitions(hst_mods PRIVATE HST_MODS)
set_property(SOURCE core/core.cpp PROPERTY COMPILE_DEFINITIONS "HST_VERSION=\"${PROJECT_VERSION}\"")
target_link_libraries(hst_mods PRIVATE ${HST_SDL_LIBRARY})
target_compile_definitions(hst PRIVATE HST_MODS)
target_link_libraries(hst PRIVATE hst_mods)
