cmake_minimum_required(VERSION 3.14)

# set the project name
project(bitfieldstreamer)

# Includes
include(CTest)
include(CTestCoverageCollectGCOV)

# Binaries
add_library(
    bitfieldstreamer_objects
    OBJECT
    src/c_lib/bitfieldstreamer_array.c
    src/c_lib/bitfieldstreamer.c
)

target_compile_options(
    bitfieldstreamer_objects
    PRIVATE -fPIC
)

# library extended functionality
add_library(
    bitfieldstreamer_static
    STATIC
)

target_link_libraries(
    bitfieldstreamer_static
    PRIVATE bitfieldstreamer_objects
)

# library dinamyc for extended compilation
add_library(
    bitfieldstreamer_shared
    SHARED
)

target_link_libraries(
    bitfieldstreamer_shared
    PRIVATE bitfieldstreamer_objects
)

# add the executable
add_executable(
    bitfieldstreamer_exec
    src/main.c
)

# link library to executable
target_link_libraries(
    bitfieldstreamer_exec
    PRIVATE bitfieldstreamer_objects
)

# library source compilation target
add_library(
    bitfieldstreamer_cpp_objects
    OBJECT
    src/cpp_lib/bitfieldstreamer_cpp.cpp
    src/cpp_lib/bitfieldstreamer_wrapper_cpp.cpp
)

target_compile_options(
    bitfieldstreamer_cpp_objects
    PRIVATE -fPIC
)

# library extended functionality
add_library(
    bitfieldstreamer_cpp_static
    STATIC
)

target_link_libraries(
    bitfieldstreamer_cpp_static
    PRIVATE bitfieldstreamer_objects
    PRIVATE bitfieldstreamer_cpp_objects
)

# library dinamyc for extended compilation
add_library(
    bitfieldstreamer_cpp_shared
    SHARED
)

target_link_libraries(
    bitfieldstreamer_cpp_shared
    PRIVATE bitfieldstreamer_objects
    PRIVATE bitfieldstreamer_cpp_objects
)

# add the executable
add_executable(
    bitfieldstreamer_cpp_exec
    src/main_cpp.cpp
)

target_link_libraries(
    bitfieldstreamer_cpp_exec
    PRIVATE bitfieldstreamer_objects
    PRIVATE bitfieldstreamer_cpp_objects
)

# CFlags for compile
include_directories("src/c_lib" "src/cpp_lib")
set(CFLAGS_ALL "${CFLAGS_ALL} -Wall -Wextra")
set(FLAGS_DEBUG "-O0 -ggdb3")
set(FLAGS_COVERAGE "${FLAGS_DEBUG} --coverage")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${CFLAGS_ALL} -ansi")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} ${FLAGS_DEBUG}")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -g")
set(CMAKE_C_FLAGS_PROFILE "${CMAKE_C_FLAGS_PROFILE} ${FLAGS_COVERAGE}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${CFLAGS_ALL} -std=c++14")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} ${FLAGS_DEBUG}")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -g")
set(CMAKE_CXX_FLAGS_PROFILE "${CMAKE_CXX_FLAGS_PROFILE} ${FLAGS_COVERAGE}")

# Tests
add_test(NAME CBitFieldStreamer COMMAND bitfieldstreamer_exec)
SET_TESTS_PROPERTIES(CBitFieldStreamer
                     PROPERTIES DEPENDS bitfieldstreamer_exec)

add_test(NAME CPPBitFieldStreamer COMMAND bitfieldstreamer_cpp_exec)
SET_TESTS_PROPERTIES(CPPBitFieldStreamer
                     PROPERTIES DEPENDS bitfieldstreamer_cpp_exec)

# This command forces the executables of test to be built before check
add_custom_target(check COMMAND ${CMAKE_CTEST_COMMAND}
                  DEPENDS bitfieldstreamer_exec bitfieldstreamer_cpp_exec)

# Code coverage
if (CMAKE_BUILD_TYPE MATCHES profile)
# Debug path
#    message("GCOV")
#    message(${CMAKE_SOURCE_DIR})
#    message(${CMAKE_CURRENT_BINARY_DIR})
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.gcov
        COMMAND gcovr -r ${CMAKE_SOURCE_DIR} --object-directory ${CMAKE_CURRENT_BINARY_DIR} -o ${CMAKE_PROJECT_NAME}.gcov
    )
    add_custom_target(
        gcov_${CMAKE_PROJECT_NAME}.gcov 
        DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.gcov
    )
endif()

install(TARGETS bitfieldstreamer_exec)
install(TARGETS bitfieldstreamer_cpp_exec)
install(TARGETS bitfieldstreamer_static)
install(TARGETS bitfieldstreamer_shared)
