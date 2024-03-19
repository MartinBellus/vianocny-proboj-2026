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

std::expected<std::vector<std::vector<Pixel>>, unsigned> read_bmp(std::string);