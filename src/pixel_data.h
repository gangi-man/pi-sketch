#pragma once
#include <stdint.h>

struct PixelData {
    const uint16_t width;
    const uint16_t height;
    const uint8_t* pixels;

    uint8_t getPixel(uint16_t x, uint16_t y) const {
        if ((x<0) || (x>=width) ||
            (y<0) || (y>=height))
            return 0xe0;
        
        return pixels[y*width + x];
    }
};


#include "testsprite.h"
#include "mode/mode_option_images.h"
