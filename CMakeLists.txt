cmake_minimum_required(VERSION 3.10)


# set the project name
project(bitfieldstreamer)

# add the executable
add_executable(bitfieldstreamer src/main.c src/bitfieldstreamer.c)

# CFlafs for compile
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -ansi -O0 -Wall -Wextra -ggdb3")
