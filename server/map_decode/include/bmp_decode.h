#pragma once

#include <stdint.h>
#include <string>
#include <expected>
#include <vector>
#include <compare>

// TODO mozno treba checkovat este, ci sa ukladaju RGB alebo BGR
struct Pixel{
    uint8_t R, G, B;
    auto operator<=> (const Pixel&) const = default;
};

/// @brief Read BMP file and return its content
/// @param path path to the BMP file
/// @return 2d vector of image Pixels or error code
std::expected<std::vector<std::vector<Pixel>>, unsigned> read_bmp(std::string);