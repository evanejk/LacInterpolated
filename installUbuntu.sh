#!/bin/bash -e

CONFIG_DIR=~/.LAC
LAC_DIR=/usr/bin
RESOURCE_DIR=/usr/share/lac
EXECUTABLE_DIR=$LAC_DIR
MUSIC_DIR=$RESOURCE_DIR/music
SOUNDS_DIR=$RESOURCE_DIR/sounds
MODELS_DIR=$RESOURCE_DIR/models
TEXTURES_DIR=$RESOURCE_DIR/textures

# Safely create all directories if they don't exist
# (mkdir -p prints nothing and won't fail if the directory already exists)
mkdir -p "$LAC_DIR"
mkdir -p "$RESOURCE_DIR"
mkdir -p "$EXECUTABLE_DIR"

# Copy main executable files
echo "Copying main executable file..."
cp bin/Release/Lac09p94E "$EXECUTABLE_DIR/lac"
chmod +x "$EXECUTABLE_DIR/lac"

echo "$RESOURCE_DIR will be used for resources. Copying icon there..."
cp lac.png "$RESOURCE_DIR/lac.png"
chmod +r "$RESOURCE_DIR/lac.png" 

echo "Copying DefaultHeightMap.LAC into $RESOURCE_DIR"
cp DefaultHeightMap.LAC "$RESOURCE_DIR/DefaultHeightMap.LAC"
chmod +r "$RESOURCE_DIR/DefaultHeightMap.LAC"

# Handle Music Files
mkdir -p "$MUSIC_DIR"
echo "Copying music files into music subdirectory...."
cp bin/music/* "$MUSIC_DIR/"
chmod +r "$MUSIC_DIR"/*

# Handle Sounds Files
mkdir -p "$SOUNDS_DIR"
echo "Copying sound files into sounds subdirectory...."
cp bin/sounds/* "$SOUNDS_DIR/"
chmod +r "$SOUNDS_DIR"/*

# Handle Models Files
mkdir -p "$MODELS_DIR"
echo "Copying model files into models subdirectory...."
cp bin/models/* "$MODELS_DIR/"
chmod +r "$MODELS_DIR"/*

# Handle Textures Files
mkdir -p "$TEXTURES_DIR"
echo "Copying texture files into textures subdirectory...."
cp bin/textures/* "$TEXTURES_DIR/"
chmod +r "$TEXTURES_DIR"/*

echo
echo "A fresh copy of LINUX AIR COMBAT has been installed."
echo
exit 0
