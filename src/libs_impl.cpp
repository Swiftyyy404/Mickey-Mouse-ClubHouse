// Single-header libraries need their implementation compiled exactly once.
// That happens here, so every other file can just #include the header.

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
