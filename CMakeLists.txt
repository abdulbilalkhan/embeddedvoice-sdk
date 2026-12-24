cmake_minimum_required(VERSION 3.16)
project(embeddedvoice_sdk VERSION 0.2.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(embeddedvoice
    src/ev_sdk.c
    src/ev_tts.c
    src/ev_stt.c
    src/ev_audio.c
    src/ev_engine.c
)
target_include_directories(embeddedvoice PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(embeddedvoice PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_options(embeddedvoice PRIVATE
    $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Werror>
)

option(EV_BUILD_TESTS "Build EmbeddedVoice SDK tests" ON)
if(EV_BUILD_TESTS)
    enable_testing()
    foreach(test_name IN ITEMS smoke audio engine)
        add_executable(ev_${test_name}_test tests/test_${test_name}.c)
        target_link_libraries(ev_${test_name}_test PRIVATE embeddedvoice)
        target_compile_options(ev_${test_name}_test PRIVATE
            $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Werror>
        )
        add_test(NAME ev_${test_name}_test COMMAND ev_${test_name}_test)
    endforeach()
endif()
