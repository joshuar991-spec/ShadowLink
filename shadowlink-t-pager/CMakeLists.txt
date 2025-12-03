cmake_minimum_required(VERSION 3.13)

project(ShadowlinkTPager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Setup strict warning flags to detect issues early
if(MSVC)
    set(COMMON_WARNING_FLAGS /W4)
    if(DESKTOP_BUILD)
        set(WERROR_FLAG /WX)
    else()
        set(WERROR_FLAG )
    endif()
else()
    set(COMMON_WARNING_FLAGS -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Wformat=2)
    if(DESKTOP_BUILD)
        set(WERROR_FLAG -Werror)
    else()
        set(WERROR_FLAG )
    endif()
endif()

# Option to build for desktop (use host mocks for Arduino/LoRa)
option(DESKTOP_BUILD "Build the project for desktop/testing with mock drivers" OFF)
option(STRICT_WARNINGS "Enable strict warning flags across all targets" OFF)
option(SANITIZE "Enable sanitizers (e.g., ASan/UBSan) for DESKTOP_BUILD" OFF)

if(DESKTOP_BUILD)
    message(STATUS "Configuring Desktop build: enabling host mocks and include paths")
    include_directories(${CMAKE_SOURCE_DIR}/include/host)
    add_definitions(-DDESKTOP_BUILD)
endif()

# Sanitizer flags for GCC/Clang on desktop (ASAN/UBSAN)
set(SANITIZER_FLAGS)
if(SANITIZE)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        if(WIN32)
            message(WARNING "Sanitizer option requested, but sanitizers on Windows/MinGW may not be supported. Skipping SANITIZE on this host.")
        else()
            set(SANITIZER_FLAGS -fsanitize=address,undefined,leak -fno-omit-frame-pointer)
            # Prefer a debug-friendly optimization level when using sanitizers
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O1")
            set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O1")
        endif()
    else()
        message(WARNING "Sanitizer option requested but unsupported compiler (only GCC/Clang supported for sanitizers)")
    endif()
endif()

include_directories(include)
include_directories(src)
include_directories(lib/lora_driver/include)

# Gather sources and build a library so tests and the main exe can link to the same code
file(GLOB_RECURSE SHADOWLINK_SOURCES
    src/*.cpp
    lib/lora_driver/src/*.cpp
)

# Exclude `main.cpp` and any test runner files from the library
list(REMOVE_ITEM SHADOWLINK_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)
list(REMOVE_ITEM SHADOWLINK_SOURCES ${CMAKE_SOURCE_DIR}/src/temp_test.cpp)
list(REMOVE_ITEM SHADOWLINK_SOURCES ${CMAKE_SOURCE_DIR}/src/shadowlink_cli.cpp)

add_library(shadowlink_core STATIC ${SHADOWLINK_SOURCES})

# Apply warning flags to the core library and executables
if(STRICT_WARNINGS)
    target_compile_options(shadowlink_core PRIVATE ${COMMON_WARNING_FLAGS} ${WERROR_FLAG})
else()
    target_compile_options(shadowlink_core PRIVATE ${COMMON_WARNING_FLAGS})
endif()
if(SANITIZER_FLAGS)
    target_compile_options(shadowlink_core PRIVATE ${SANITIZER_FLAGS})
    target_link_options(shadowlink_core PRIVATE ${SANITIZER_FLAGS})
endif()

if(DESKTOP_BUILD)
    add_executable(shadowlink_t_pager src/temp_test.cpp)
    add_executable(shadowlink_cli src/shadowlink_cli.cpp)
else()
    add_executable(shadowlink_t_pager src/main.cpp)
endif()
target_link_libraries(shadowlink_t_pager PRIVATE shadowlink_core)
if(DESKTOP_BUILD)
    target_link_libraries(shadowlink_cli PRIVATE shadowlink_core)
endif()

if(DESKTOP_BUILD)
    # Add test mock include path
    include_directories(${CMAKE_SOURCE_DIR}/test/mocks)
    include(FetchContent)
    # Fetch Catch2 (single header) using zip URL to avoid requiring git
    FetchContent_Declare(
        catch2
        URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.4.0.zip
    )
    FetchContent_MakeAvailable(catch2)

    add_executable(shadowlink_tests test/test_shadowlink.cpp)
    target_link_libraries(shadowlink_tests PRIVATE Catch2::Catch2WithMain shadowlink_core)
    target_include_directories(shadowlink_tests PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/include/host ${CMAKE_SOURCE_DIR}/test/mocks ${CMAKE_SOURCE_DIR}/test ${catch2_SOURCE_DIR}/single_include)
    enable_testing()
    add_test(NAME shadowlink_tests COMMAND shadowlink_tests)
    if(STRICT_WARNINGS)
        target_compile_options(shadowlink_tests PRIVATE ${COMMON_WARNING_FLAGS} ${WERROR_FLAG})
    else()
        target_compile_options(shadowlink_tests PRIVATE ${COMMON_WARNING_FLAGS})
    endif()
    if(SANITIZER_FLAGS)
        target_compile_options(shadowlink_tests PRIVATE ${SANITIZER_FLAGS})
        target_link_options(shadowlink_tests PRIVATE ${SANITIZER_FLAGS})
    endif()
endif()

if(STRICT_WARNINGS)
    target_compile_options(shadowlink_t_pager PRIVATE ${COMMON_WARNING_FLAGS} ${WERROR_FLAG})
    if(DESKTOP_BUILD)
        target_compile_options(shadowlink_cli PRIVATE ${COMMON_WARNING_FLAGS} ${WERROR_FLAG})
    endif()
else()
    target_compile_options(shadowlink_t_pager PRIVATE ${COMMON_WARNING_FLAGS})
    if(DESKTOP_BUILD)
        target_compile_options(shadowlink_cli PRIVATE ${COMMON_WARNING_FLAGS})
    endif()
endif()
if(SANITIZER_FLAGS)
    target_compile_options(shadowlink_t_pager PRIVATE ${SANITIZER_FLAGS})
    target_link_options(shadowlink_t_pager PRIVATE ${SANITIZER_FLAGS})
    if(DESKTOP_BUILD)
        target_compile_options(shadowlink_cli PRIVATE ${SANITIZER_FLAGS})
        target_link_options(shadowlink_cli PRIVATE ${SANITIZER_FLAGS})
    endif()
endif()