cmake_minimum_required(VERSION 3.16)
project(embeddedvoice_sdk VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(EV_BUILD_TESTS "Build EmbeddedVoice SDK tests" ON)
option(EV_BUILD_WALNUT_OSI_BRIDGE "Build vendor-neutral Walnut OSI binding bridge" ON)

add_library(embeddedvoice
    src/ev_sdk.c
    src/ev_audio.c
    src/ev_osal.c
    src/ev_tts.c
    src/ev_stt.c
    src/ev_soundbox.c
)
if(EV_BUILD_WALNUT_OSI_BRIDGE)
    target_sources(embeddedvoice PRIVATE platform/walnut_osi/ev_walnut_port.c)
endif()

target_include_directories(embeddedvoice PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(embeddedvoice PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_options(embeddedvoice PRIVATE
    $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Werror>
)

if(EV_BUILD_TESTS)
    enable_testing()
    add_executable(ev_smoke_test tests/test_smoke.c)
    target_link_libraries(ev_smoke_test PRIVATE embeddedvoice)
    add_test(NAME ev_smoke_test COMMAND ev_smoke_test)

    add_executable(ev_soundbox_queue_test tests/test_soundbox_queue.c)
    target_link_libraries(ev_soundbox_queue_test PRIVATE embeddedvoice)
    add_test(NAME ev_soundbox_queue_test COMMAND ev_soundbox_queue_test)

    add_executable(ev_osal_test tests/test_osal.c)
    target_link_libraries(ev_osal_test PRIVATE embeddedvoice)
    add_test(NAME ev_osal_test COMMAND ev_osal_test)
endif()
