cmake_minimum_required(VERSION 3.14)
project(SoundProcessor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/config.txt ${CMAKE_CURRENT_BINARY_DIR}/config.txt COPYONLY)

add_library(sound_processor_lib
    src/core/sound_processor.cpp
    src/core/pipeline.cpp
    src/core/converter.cpp
    src/core/config_parser.cpp
    src/core/registry.cpp
    src/core/wav_io.cpp
    src/converters/mute.cpp
    src/converters/mix.cpp
    src/converters/gain.cpp
)

add_executable(sound_processor
    src/main.cpp
)

target_link_libraries(sound_processor sound_processor_lib)

if(NOT TARGET gtest)
    include(FetchContent)
    
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()

add_executable(sound_processor_tests
    test/sound_processor_tests.cpp
    test/converter_tests.cpp
    test/wav_io_tests.cpp
    test/config_parser_tests.cpp
)

target_include_directories(sound_processor_tests PRIVATE
    src/core
    src/converters
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${googletest_SOURCE_DIR}/googletest/include
)

target_include_directories(sound_processor_lib PUBLIC
    src/core
    src/converters
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(sound_processor_tests
    sound_processor_lib
    gtest
    gtest_main
)

include(GoogleTest)
gtest_discover_tests(sound_processor_tests)

target_compile_options(sound_processor_tests PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_compile_options(sound_processor PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_compile_options(sound_processor_lib PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)