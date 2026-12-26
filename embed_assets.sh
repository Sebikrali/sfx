#! /bin/bash

root=$(pwd)

mkdir -p ./core/assets/shaders
mkdir -p ./core/assets/fonts
mkdir -p ./core/assets/textures

cd ./assets/shaders/
for shader in *; do
    xxd -i $shader > ../../core/assets/shaders/$(basename "$shader").h
done

cd $root/assets/fonts/
for font in *; do
    xxd -i $font > ../../core/assets/fonts/$(basename "$font").h
done

cd $root/assets/textures/
for tex in *; do
    xxd -i $tex > ../../core/assets/textures/$(basename "$tex").h
done
