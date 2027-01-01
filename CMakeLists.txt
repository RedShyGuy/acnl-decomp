# Animal Crossing: New Leaf - Welcome amiibo (USA 1.5) decompilation.
#
# Configure (ARMCC 4.1 [Build 1049]; the only toolchain, see docs/matching.md):
#   cmake -B build/armcc -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/armcc.cmake -DARMCC_DIR=<installation>
#
# Targets:
#   all             compile every unit (libraries, game, CRO modules) to objects
#   match           compare the compiled functions byte for byte with orig/<version>/code.elf
#   progress        print the decompilation progress (needs a previous match)
cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/toolchains/armcc.cmake" CACHE FILEPATH "")
endif()

project(acnl_decomp LANGUAGES C CXX ASM)

# CMake's own flags add --depend_single_line, which writes a broken list for --multifile (only the headers of the
# first file are found): without it every file of a group gets its own rules
foreach(lang C CXX)
    set(CMAKE_DEPFILE_FLAGS_${lang} "--depend=<DEP_FILE> --no_depend_system_headers")
endforeach()

# compile_commands.json in the build directory (for IDEs)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(DECOMP_VERSION "0004000000086300" CACHE STRING "Game version to build")
set(DECOMP_CONFIG "${CMAKE_SOURCE_DIR}/config/${DECOMP_VERSION}")
set(DECOMP_ORIG "${CMAKE_SOURCE_DIR}/orig/${DECOMP_VERSION}")
set(DECOMP_MAKECRO "" CACHE STRING "Command that packs a module's objects into a .cro (optional)")

if(NOT EXISTS "${DECOMP_ORIG}/code.elf")
    message(WARNING "orig/${DECOMP_VERSION}/code.elf is missing - see README.md (\"Setup\").")
endif()

find_package(Python3 REQUIRED COMPONENTS Interpreter)
# devkitPro's PICA200 shader assembler (the shaders of the libraries are picasso sources)
find_program(DECOMP_PICASSO picasso HINTS "$ENV{DEVKITPRO}/tools/bin" "C:/devkitPro/tools/bin" "/opt/devkitpro/tools/bin")
include(cmake/Decomp.cmake)

decomp_global_includes()
add_compile_definitions(DECOMP_VERSION_${DECOMP_VERSION}=1)

# --------------------------------------------------------------- units
# libraries (lib/<name>): CTR-SDK (nn), NintendoWare (nw), sead / pead, ...
file(GLOB lib_dirs LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/lib/*")
foreach(dir ${lib_dirs})
    if(IS_DIRECTORY "${dir}/src")
        get_filename_component(name "${dir}" NAME)
        decomp_add_unit(lib_${name} "${dir}/src" LIBRARY)
    endif()
endforeach()

# the game itself (static part of code.bin)
decomp_add_unit(garden "${CMAKE_SOURCE_DIR}/src" GAME)

# CRO modules (romfs:/cro/*.cro), modules/_shared holds classes used by several modules
file(GLOB module_dirs LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/modules/*")
foreach(dir ${module_dirs})
    if(IS_DIRECTORY "${dir}/src")
        get_filename_component(name "${dir}" NAME)
        decomp_add_module(${name})
    endif()
endforeach()

# Thumb code (*Thumb.cpp: part of the C library and of the game)
file(GLOB_RECURSE thumb_sources "${CMAKE_SOURCE_DIR}/lib/*Thumb.cpp" "${CMAKE_SOURCE_DIR}/src/*Thumb.cpp")
set_property(SOURCE ${thumb_sources} APPEND PROPERTY COMPILE_OPTIONS "--thumb")
# The Thumb code of the C library was compiled for size (-O2 -Ospace: the deleting destructors of the type_info
# classes call the complete ones, +21 functions; the Thumb code of the game is -O3 -Otime like the rest)
file(GLOB_RECURSE clib_thumb_sources "${CMAKE_SOURCE_DIR}/lib/clib/*Thumb.cpp")
set_property(SOURCE ${clib_thumb_sources} APPEND PROPERTY COMPILE_OPTIONS -O2 -Ospace)

# The modules of nn that came compiled with the system's library keep integers out of the VFP registers;
# pia and nex (and the game) use them to move words.
file(GLOB_RECURSE nofpreg_sources "${CMAKE_SOURCE_DIR}/lib/nn/src/*.cpp" "${CMAKE_SOURCE_DIR}/lib/nn/src/*.c")
list(FILTER nofpreg_sources EXCLUDE REGEX "/nn/(math|nex|pia)/")
set_property(SOURCE ${nofpreg_sources} APPEND PROPERTY COMPILE_OPTIONS "--no_allow_fpreg_for_nonfpdata")

# The census functions were compiled with inlining only where the source asks for it: their clamp (an inline function) is
# inlined at all 165 places and the Add...Total functions next to it are called (see docs/matching.md)
set_property(SOURCE "${CMAKE_SOURCE_DIR}/src/Sv/dSvCensus.cpp" APPEND PROPERTY COMPILE_OPTIONS "--no_autoinline")

# The C library defines the functions that ARMCC's standard headers declare in namespace std. Like ARM's own
# library sources it turns off the using-declarations that bring them into the global namespace.
if(TARGET lib_clib)
    target_compile_definitions(lib_clib PRIVATE
        __CTYPE_NO_EXPORTS __LOCALE_NO_EXPORTS __MATH_NO_EXPORTS __SIGNAL_NO_EXPORTS __STDIO_NO_EXPORTS
        __STDLIB_NO_EXPORTS __STRING_NO_EXPORTS __TIME_NO_EXPORTS __WCHAR_NO_EXPORTS __WCTYPE_NO_EXPORTS)
endif()

get_property(units GLOBAL PROPERTY DECOMP_UNITS)

# --------------------------------------------------------------- tools
add_custom_target(match
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/decomp/match.py"
            --version ${DECOMP_VERSION} --build-dir "${CMAKE_BINARY_DIR}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    DEPENDS ${units}
    USES_TERMINAL
    COMMENT "Comparing the compiled functions with the original")

add_custom_target(progress
    COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/decomp/progress.py"
            --version ${DECOMP_VERSION} --build-dir "${CMAKE_BINARY_DIR}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL)
