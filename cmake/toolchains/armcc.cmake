# The toolchain of the project: ARM C/C++ Compiler 4.1 [Build 1049], the compiler of the original.
#
#   cmake -B build/armcc -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/armcc.cmake -DARMCC_DIR=<installation>
#
# ARMCC_DIR (or the environment variable of the same name) is the directory with bin/armcc and include/. The
# compiler is not part of the project and must never be committed.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

if(NOT ARMCC_DIR)
    set(ARMCC_DIR "$ENV{ARMCC_DIR}")
endif()
file(TO_CMAKE_PATH "${ARMCC_DIR}" ARMCC_DIR)
if(CMAKE_HOST_WIN32)
    set(_exe ".exe")
else()
    set(_exe "")
endif()
if(NOT EXISTS "${ARMCC_DIR}/bin/armcc${_exe}")
    message(FATAL_ERROR "ARMCC_DIR must name the installation of ARMCC 4.1 [Build 1049] (the directory with bin/armcc)")
endif()
set(ARMCC_DIR "${ARMCC_DIR}" CACHE PATH "Installation of ARMCC 4.1 [Build 1049]")
set(CMAKE_TRY_COMPILE_PLATFORM_VARIABLES ARMCC_DIR)

set(CMAKE_C_COMPILER "${ARMCC_DIR}/bin/armcc${_exe}")
set(CMAKE_CXX_COMPILER "${ARMCC_DIR}/bin/armcc${_exe}")
# the hand-written assembly of the original (*.s)
set(CMAKE_ASM_COMPILER "${ARMCC_DIR}/bin/armasm${_exe}")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# The options of the original as far as they are known (docs/matching.md has the measurements):
#   -O3 -Otime               the loop unrolling and the inlining of the original
#   --fpmode=fast            sqrtf is the bare instruction (none of the 149 functions with a vsqrt tests for errors)
#   --split_sections         one section per function (the original's functions are ordered one by one)
#   --signed_chars           the original reads char with ldrsb
#   --debug --no_debug_macros  no influence on the code
#   --diag_suppress=2553     offsetof of classes with a base or a constructor (our layout checks)
#   --no_multibyte_chars     the sources are UTF-8; without it the compiler asks for a locale
set(DECOMP_ARMCC_FLAGS
    "--cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork -O3 -Otime --fpmode=fast --split_sections --signed_chars --gnu --debug --no_debug_macros --no_multibyte_chars --diag_suppress=2553"
    CACHE STRING "ARMCC options used for every source file")
# <...> are the headers of the C library and of the C++ library (Rogue Wave) that came with the compiler
set(_flags "${DECOMP_ARMCC_FLAGS} -J\"${ARMCC_DIR}/include\"")
set(CMAKE_C_FLAGS_INIT "${_flags} --c99")
set(CMAKE_CXX_FLAGS_INIT "${_flags} --cpp --no_exceptions --rtti")
set(CMAKE_ASM_FLAGS_INIT "--cpu=MPCore --fpu=VFPv2 --apcs=/hardfp/interwork --debug")
