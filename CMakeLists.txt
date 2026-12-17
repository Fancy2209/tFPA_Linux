
cmake_minimum_required(VERSION 3.16)
project(tFPAWrapper VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(TARGET_NAME "tFPA")
set(BUILD_DIR "build")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -Wall -O2 -ffunction-sections ${ARCH_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -O2 -ffunction-sections ${ARCH_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -g ${ARCH_FLAGS} -Wl,-Map,${TARGET_NAME}.map")

# ---- Sources ----
set(SOURCES
    third-party/FalsoJNI/FalsoJNI.c
    third-party/FalsoJNI/FalsoJNI_ImplBridge.c
    third-party/FalsoJNI/FalsoJNI_Logger.c
    third-party/FalsoJNI/converter.c

    third-party/AFakeNative/AConfiguration.cpp
    third-party/AFakeNative/AAssetManager.cpp
    third-party/AFakeNative/AFakeNative_Utils.cpp
    third-party/AFakeNative/ALooper.cpp
    third-party/AFakeNative/ANativeActivity.cpp
    third-party/AFakeNative/ASensor.cpp
    third-party/AFakeNative/ANativeWindow.cpp
    third-party/AFakeNative/AInput.cpp

    third-party/opensles/libopensles/OpenSLESUT.c
    third-party/opensles/libopensles/MPH_to.c
    third-party/opensles/libopensles/OpenSLES_IID.c
    third-party/opensles/libopensles/classes.c
    third-party/opensles/libopensles/devices.c
    third-party/opensles/libopensles/trace.c
    third-party/opensles/libopensles/locks.c
    third-party/opensles/libopensles/sles.c
    third-party/opensles/libopensles/sllog.c
    third-party/opensles/libopensles/SndFile.c
    third-party/opensles/libopensles/SDL.c
    third-party/opensles/libopensles/IOutputMix.c
    third-party/opensles/libopensles/IOutputMixExt.c
    third-party/opensles/libopensles/sync.c
    third-party/opensles/libopensles/IID_to_MPH.c
    third-party/opensles/libopensles/ThreadPool.c
    third-party/opensles/libopensles/C3DGroup.c
    third-party/opensles/libopensles/CAudioPlayer.c
    third-party/opensles/libopensles/CAudioRecorder.c
    third-party/opensles/libopensles/CEngine.c
    third-party/opensles/libopensles/COutputMix.c
    third-party/opensles/libopensles/IBassBoost.c
    third-party/opensles/libopensles/IBufferQueue.c
    third-party/opensles/libopensles/IEffectSend.c
    third-party/opensles/libopensles/IEngine.c
    third-party/opensles/libopensles/IEnvironmentalReverb.c
    third-party/opensles/libopensles/IEqualizer.c
    third-party/opensles/libopensles/IMuteSolo.c
    third-party/opensles/libopensles/IObject.c
    third-party/opensles/libopensles/IPlay.c
    third-party/opensles/libopensles/IPlaybackRate.c
    third-party/opensles/libopensles/IPrefetchStatus.c
    third-party/opensles/libopensles/IPresetReverb.c
    third-party/opensles/libopensles/IRecord.c
    third-party/opensles/libopensles/ISeek.c
    third-party/opensles/libopensles/IVirtualizer.c
    third-party/opensles/libopensles/IVolume.c
    
    src/gles1.c

    src/main.c
    src/config.c
    src/error.c
    src/imports.c
    src/opengl.cpp
    src/so_util.c
    src/util.c
    src/java.c
)

add_executable(${TARGET_NAME} ${SOURCES})
target_compile_definitions(${TARGET_NAME} PRIVATE ${PLATFORM_DEFINES})
add_definitions(-DUSE_OUTPUTMIXEXT -DUSE_SDL -DUSE_SNDFILE -DHAVE_PTHREAD)
target_include_directories(${TARGET_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third-party/opensles/include
    ${CMAKE_SOURCE_DIR}/third-party/FalsoJNI
    ${CMAKE_SOURCE_DIR}/third-party
    #${CMAKE_SOURCE_DIR}/src/hooks
)

# ---- Dependencies via pkg-config ----
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(EGL REQUIRED IMPORTED_TARGET egl)
pkg_check_modules(GLESV2 REQUIRED IMPORTED_TARGET glesv2)
pkg_check_modules(SNDFILE REQUIRED IMPORTED_TARGET sndfile)

target_link_libraries(${TARGET_NAME} PRIVATE
    PkgConfig::SDL3
    PkgConfig::EGL
    PkgConfig::GLESV2
    PkgConfig::SNDFILE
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

