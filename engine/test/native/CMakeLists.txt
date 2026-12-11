cmake_minimum_required(VERSION 3.22)
project(vespera_engine_host_tests LANGUAGES CXX)
find_package(JNI REQUIRED)
enable_testing()

add_executable(utf8_test
    utf8_test.cpp
    ../../../native/src/utf8.cpp
)
target_include_directories(utf8_test PRIVATE ../../../native/include)
target_compile_features(utf8_test PRIVATE cxx_std_17)
target_compile_options(utf8_test PRIVATE -Wall -Wextra -Werror -pedantic)
add_test(NAME utf8_test COMMAND utf8_test)

add_executable(launch_config_test
    launch_config_test.cpp
    ../../../native/src/launch_config.cpp
)
target_include_directories(launch_config_test PRIVATE ../../../native/include)
target_compile_features(launch_config_test PRIVATE cxx_std_17)
target_compile_options(launch_config_test PRIVATE -Wall -Wextra -Werror -pedantic)
add_test(NAME launch_config_test COMMAND launch_config_test)

add_library(fake_jli SHARED fake_jli.cpp)
target_include_directories(fake_jli PRIVATE ${JNI_INCLUDE_DIRS})
set_target_properties(fake_jli PROPERTIES OUTPUT_NAME jli)

add_executable(jli_adapter_test
    jli_adapter_test.cpp
    host_log.cpp
    ../../../native/src/jvm_bootstrap.cpp
    ../../../native/src/launch_config.cpp
)
target_include_directories(jli_adapter_test PRIVATE ../../../native/include ${JNI_INCLUDE_DIRS})
target_compile_features(jli_adapter_test PRIVATE cxx_std_17)
target_compile_options(jli_adapter_test PRIVATE -Wall -Wextra -Werror -pedantic)
target_compile_definitions(jli_adapter_test PRIVATE FAKE_JLI_PATH="$<TARGET_FILE:fake_jli>")
target_link_libraries(jli_adapter_test PRIVATE ${CMAKE_DL_LIBS})
add_dependencies(jli_adapter_test fake_jli)
add_test(NAME jli_adapter_test COMMAND jli_adapter_test)
