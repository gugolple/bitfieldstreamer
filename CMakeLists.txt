cmake_minimum_required(VERSION 3.10)

# set the project name
project(bitfieldstreamer)

# library extended functionality
add_library(
	bitfieldstreamer_static
	STATIC
	$<TARGET_OBJECTS:bitfieldstreamer_objects>
)

# library dinamyc for extended compilation
add_library(
	bitfieldstreamer_shared
	SHARED
	$<TARGET_OBJECTS:bitfieldstreamer_objects>
)

# library source compilation target
add_library(
	bitfieldstreamer_objects
	OBJECT
	src/c_lib/bitfieldstreamer.c
	src/c_lib/bitfieldstreamer_array.c
)

# add flags to library
target_compile_options(
	bitfieldstreamer_objects
	PRIVATE -fPIC
)

# add the executable
add_executable(
	bitfieldstreamer
	src/main.c
)

# link library to executable
target_link_libraries(
	bitfieldstreamer
	PUBLIC bitfieldstreamer_static
)

# CFlafs for compile
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ansi -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -O0 -ggdb3")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -g")