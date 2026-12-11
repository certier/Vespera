cmake_minimum_required(VERSION 3.22.1)
project(vespera_engine LANGUAGES C CXX)
if(NOT ANDROID)
    message(FATAL_ERROR "Android NDK toolchain required")
endif()
if(NOT ANDROID_ABI STREQUAL "arm64-v8a" AND NOT ANDROID_ABI STREQUAL "x86_64")
    message(FATAL_ERROR "Unsupported ABI: ${ANDROID_ABI}")
endif()
if(CMAKE_SYSTEM_VERSION VERSION_LESS "26")
    message(FATAL_ERROR "Vespera engine requires Android API 26 or newer; got ${CMAKE_SYSTEM_VERSION}")
endif()
add_library(vespera_engine SHARED
    ../native/src/engine_jni.cpp
    ../native/src/jvm_bootstrap.cpp
    ../native/src/launch_config.cpp
    ../native/src/log.cpp
    ../native/src/utf8.cpp
)
target_include_directories(vespera_engine PRIVATE ../native/include)
target_compile_features(vespera_engine PRIVATE cxx_std_17)
target_compile_options(vespera_engine PRIVATE -Wall -Wextra -Werror -fvisibility=hidden)
target_link_libraries(vespera_engine PRIVATE android log dl)
