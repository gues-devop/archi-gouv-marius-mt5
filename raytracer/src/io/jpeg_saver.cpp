#include "image/jpeg_saver.h"

#include <cstddef>
#include <cstdio>
#include <csetjmp>
#include <jpeglib.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct JpegErrorManager {
    jpeg_error_mgr base;
    std::jmp_buf jumpBuffer;
    char message[JMSG_LENGTH_MAX];
};

void handleJpegError(j_common_ptr commonInfo) {
    auto* error = reinterpret_cast<JpegErrorManager*>(commonInfo->err);
    (*commonInfo->err->format_message)(commonInfo, error->message);
    std::longjmp(error->jumpBuffer, 1);
}

unsigned char toByte(double component) {
    if (!std::isfinite(component)) {
        throw std::invalid_argument("Colour components must be finite");
    }

    const double clamped = std::clamp(component, 0.0, 1.0);
    return static_cast<unsigned char>(std::lround(clamped * 255.0));
}
}

void JpegSaver::save(
    Image& image,
    const std::filesystem::path& outputPath
) {
    std::vector<JSAMPLE> pixels;
    pixels.reserve(
        static_cast<std::size_t>(image.width()) * image.height() * 3
    );

    for (unsigned int y = 0; y < image.height(); ++y) {
        for (unsigned int x = 0; x < image.width(); ++x) {
            const Colour& colour = image.pixel(x, y);
            pixels.push_back(toByte(colour.r()));
            pixels.push_back(toByte(colour.g()));
            pixels.push_back(toByte(colour.b()));
        }
    }

    const std::string outputFilename = outputPath.string();
    std::FILE* file = std::fopen(outputFilename.c_str(), "wb");
    if (!file) {
        throw std::runtime_error(
            "Failed to open JPEG output file: " + outputFilename
        );
    }

    jpeg_compress_struct compressor{};
    JpegErrorManager error{};
    compressor.err = jpeg_std_error(&error.base);
    error.base.error_exit = handleJpegError;
    volatile bool compressorCreated = false;

    if (setjmp(error.jumpBuffer)) {
        if (compressorCreated) {
            jpeg_destroy_compress(&compressor);
        }
        std::fclose(file);
        throw std::runtime_error(
            "Failed to save JPEG: " + std::string(error.message)
        );
    }

    jpeg_create_compress(&compressor);
    compressorCreated = true;
    jpeg_stdio_dest(&compressor, file);
    compressor.image_width = image.width();
    compressor.image_height = image.height();
    compressor.input_components = 3;
    compressor.in_color_space = JCS_RGB;

    jpeg_set_defaults(&compressor);
    jpeg_set_quality(&compressor, 95, TRUE);
    jpeg_start_compress(&compressor, TRUE);

    while (compressor.next_scanline < compressor.image_height) {
        JSAMPROW row = pixels.data() +
            static_cast<std::size_t>(compressor.next_scanline) *
            compressor.image_width * 3;
        jpeg_write_scanlines(&compressor, &row, 1);
    }

    jpeg_finish_compress(&compressor);
    jpeg_destroy_compress(&compressor);
    if (std::fclose(file) != 0) {
        throw std::runtime_error("Failed to finish writing JPEG output file");
    }
}
