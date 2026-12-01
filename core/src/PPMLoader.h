#pragma once
#include <string>
#include <cstdint>
struct size2 {
    uint32_t x, y;
};
void loadPPM(const std::string filename, uint32_t **pbuffer, size2 *res);
