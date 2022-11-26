#!/bin/bash
PATH_TO_BUILD=build

rm -rv $PATH_TO_BUILD
cmake -S . -B $PATH_TO_BUILD
cd $PATH_TO_BUILD
bear -- make
cd ..
compdb -p $PATH_TO_BUILD/ list > compile_commands.json
