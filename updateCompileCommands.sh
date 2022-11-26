#!/bin/bash

cmake -S . -B build
cd build
bear -- make
cd ..
compdb -p build/ list > compile_commands.json
