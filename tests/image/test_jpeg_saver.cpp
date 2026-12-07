#include <cstddef>
#include <cstdio>

#include "image/jpeg_saver.h"

#include <catch2/catch_test_macros.hpp>
#include <jpeglib.h>

#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

TEST_CASE("JPEG saver writes an image that can be read back") {
    Image image(8, 8);
    for (unsigned int y = 0; y < image.height(); ++y) {
        for (unsigned int x = 0; x < image.width(); ++x) {
            image.setPixel(x, y, Colour(0.9, 0.2, 0.1));
        }
    }

    JpegSaver saver;
    const std::string filename =
        "raytracer_jpeg_test_" +
        std::to_string(
            std::chrono::steady_clock::now().time_since_epoch().count()
        ) +
        ".jpg";
    const std::filesystem::path outputPath =
        std::filesystem::temp_directory_path() / filename;

    saver.save(image, outputPath);

    std::FILE* file = std::fopen(outputPath.string().c_str(), "rb");
    REQUIRE(file != nullptr);

    jpeg_decompress_struct decoder{};
    jpeg_error_mgr errorManager{};
    decoder.err = jpeg_std_error(&errorManager);
    jpeg_create_decompress(&decoder);
    jpeg_stdio_src(&decoder, file);
    REQUIRE(jpeg_read_header(&decoder, TRUE) == JPEG_HEADER_OK);
    jpeg_start_decompress(&decoder);

    const unsigned int width = decoder.output_width;
    const unsigned int height = decoder.output_height;
    const int components = decoder.output_components;
    std::vector<unsigned char> pixels(
        static_cast<std::size_t>(width) * height * components
    );
    while (decoder.output_scanline < decoder.output_height) {
        JSAMPROW row = pixels.data() +
            static_cast<std::size_t>(decoder.output_scanline) *
            width * components;
        jpeg_read_scanlines(&decoder, &row, 1);
    }
    jpeg_finish_decompress(&decoder);
    jpeg_destroy_decompress(&decoder);
    std::fclose(file);
    std::filesystem::remove(outputPath);

    REQUIRE(width == 8);
    REQUIRE(height == 8);
    REQUIRE(components == 3);
    CHECK(pixels[0] > 220);
    CHECK(pixels[1] < 80);
    CHECK(pixels[2] < 50);
}
