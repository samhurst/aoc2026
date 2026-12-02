#!/bin/sh

mkdir day${1}
echo "executable ('day${1}', 'day${1}.c')" > day${1}/meson.build
touch day${1}/day${1}.c
echo "subdir('day${1}')" >> meson.build
