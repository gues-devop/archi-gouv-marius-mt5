#pragma once

#include "image/image_saver.h"

class JpegSaver : public ImageSaver {
public:
    void save(Image& image, const std::filesystem::path& outputPath) override;
};
