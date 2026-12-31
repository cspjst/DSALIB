# Copyright (c) 2026 Jeremy Simon Thornton, License: MIT
cmake_minimum_required(VERSION 3.10)

# Toolchain (DOS / I86 / wcl) comes from cmk.sh -D flags.
project(DSALIB VERSION 0.2.1 LANGUAGES C)

# Build DSA.lib as well as TEST.exe: cmake -D MAKE_LIB=ON, or flip the default here
option(MAKE_LIB "Build DSA.lib, and link TEST.exe against it" OFF)

# Compiler options
# Reference: https://users.pja.edu.pl/~jms/qnx/help/watcom/compiler-tools/cpopts.html
add_compile_options(
    -0          # 8086/8088 instructions only
    -bt=dos     # Target DOS
    -ml         # Large memory model: MUST match every program linking this lib
    -za99       # C99 (partial in OW2)
    -zp1        # 1-byte struct packing: layouts are fixed for asm
    -ox         # Full optimisation (note: implies -s, no stack checks)
    -os         # Favour size
    -d2         # Full debug info
    -w2         # Warning level 2
    -zq         # Quiet
)

# Dependencies: none

# Headers are included as "DSA/dsa_*.h" from anywhere under src/
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Versioning: written into the source tree, so a vendored copy of DSA/ carries it
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/../README.md.in
    ${CMAKE_CURRENT_SOURCE_DIR}/../README.md
    @ONLY
)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/DSA/dsa_version.h.in
    ${CMAKE_CURRENT_SOURCE_DIR}/DSA/dsa_version.h
    @ONLY
)

# Sources
# Library code: DSA/*.c only; header-only parts need no entry
file(GLOB DSA_SOURCES
    CONFIGURE_DEPENDS
    DSA/*.c
)
# Test harness and demos
file(GLOB TEST_SOURCES
    CONFIGURE_DEPENDS
    *.c
    TEST/*.c
    DEMO/*.c
)

if(MAKE_LIB)
    # DSA.lib from the library code; TEST.exe gets it only through the lib
    add_library(DSALIB STATIC ${DSA_SOURCES})
    set_target_properties(DSALIB PROPERTIES OUTPUT_NAME DSA)
    add_executable(TEST ${TEST_SOURCES})
    target_link_libraries(TEST PRIVATE DSALIB)
else()
    # Everything compiled straight into TEST.exe
    add_executable(TEST ${TEST_SOURCES} ${DSA_SOURCES})
endif()
