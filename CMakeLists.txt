cmake_minimum_required(VERSION 3.10)


# set the project name
project(bitfieldstreamer)

# add the executable
add_executable(
	bitfieldstreamer
	src/main.c
	src/bitfieldstreamer.c
	src/bitfieldstreamer_array.c
)

# CFlafs for compile
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ansi -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -O0 -ggdb3")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -g")
