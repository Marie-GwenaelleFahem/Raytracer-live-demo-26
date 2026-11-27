#include "output/jpeg_saver.h"

#include <cmath>
#include <stdexcept>
#include <vector>

#include "stb_image_write.h"

static constexpr int JPEG_QUALITY = 95;

static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255));
}

void JpegSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (int row = 0; row < image.height(); row++) {
        for (int column = 0; column < image.width(); column++) {
            Colour colour = image.pixel(column, row);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }

    int result = stbi_write_jpg(path.c_str(), image.width(), image.height(), 3, bytes.data(), JPEG_QUALITY);
    if (result == 0) {
        throw std::runtime_error("stbi_write_jpg failed for path: " + path);
    }
}
