// Single translation unit that provides the stb implementations.
// All other files include the stb headers without defining STB_*_IMPLEMENTATION.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
