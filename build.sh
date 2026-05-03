#!/bin/bash
mkdir build
cd build
cmake ..
make
mv ./music-downloader ../music-downloader
mv ./compile_commands.json ../compile_commands.json
cd ..
rm -rf build
