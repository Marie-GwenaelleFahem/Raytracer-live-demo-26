#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "colour/colour.h"
#include "image/image.h"
#include "output/jpeg_saver.h"
#include "stb_image.h"

using Catch::Matchers::WithinAbs;

// JPEG is lossy. A solid primary colour on a 2×2 block compresses with
// very little rounding at quality 95: the tolerance is 5/255 ≈ 0.02.
static constexpr double jpeg_tolerance = 5.0 / 255.0;

TEST_CASE("a JPEG file holds a solid-red image with correct dimensions and pixel values", "[jpeg]") {
    Image image(2, 2);
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 2; ++x)
            image.setPixel(x, y, Colour(1, 0, 0));

    JpegSaver saver;
    saver.save(image, "test_jpeg_saver.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* data = stbi_load("test_jpeg_saver.jpg", &width, &height, &channels, 3);

    REQUIRE(data != nullptr);
    REQUIRE(width == 2);
    REQUIRE(height == 2);

    for (int i = 0; i < width * height * 3; i += 3) {
        REQUIRE_THAT(data[i]     / 255.0, WithinAbs(1.0, jpeg_tolerance));  // R
        REQUIRE_THAT(data[i + 1] / 255.0, WithinAbs(0.0, jpeg_tolerance));  // G
        REQUIRE_THAT(data[i + 2] / 255.0, WithinAbs(0.0, jpeg_tolerance));  // B
    }

    stbi_image_free(data);
}
