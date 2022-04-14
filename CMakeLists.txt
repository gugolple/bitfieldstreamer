cmake_minimum_required(VERSION 3.14)

# set the project name
project(bitfieldstreamer)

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
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${CFLAGS_ALL} -ansi")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -O0 -ggdb3")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${CFLAGS_ALL} -std=c++14")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0 -ggdb3")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -g")