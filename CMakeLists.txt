
cmake_minimum_required(VERSION 3.16)
project(tFPAWrapper VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TARGET_NAME "tFPA")
set(BUILD_DIR "build")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -Wall -O2 -ffunction-sections ${ARCH_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -O2 -ffunction-sections ${ARCH_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -g ${ARCH_FLAGS} -Wl,-Map,${TARGET_NAME}.map")

# ---- Sources ----
set(SOURCES
    src/main.c
    src/config.c
    src/error.c
    src/imports.c
    src/so_util.c
    src/util.c
)

add_executable(${TARGET_NAME} ${SOURCES})
target_compile_definitions(${TARGET_NAME} PRIVATE ${PLATFORM_DEFINES})

target_include_directories(${TARGET_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    #${CMAKE_SOURCE_DIR}/src/hooks
)

# ---- Dependencies via pkg-config ----
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(EGL REQUIRED IMPORTED_TARGET egl)
pkg_check_modules(GLESV2 REQUIRED IMPORTED_TARGET glesv2)

target_link_libraries(${TARGET_NAME} PRIVATE
    PkgConfig::SDL3
    PkgConfig::EGL
    PkgConfig::GLESV2
    m
    dl
    stdc++
    pthread
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${TARGET_NAME} PRIVATE DEBUG=1)
endif()

message(STATUS "Build configuration:")
message(STATUS "  Target: ${TARGET_NAME}")
message(STATUS "  Architecture: ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "  Using pkg-config for all dependencies")

