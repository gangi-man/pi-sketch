#pragma once
#include "frame_buffer.h"
#include <stdint.h>


namespace Draw {
    void line(FrameBufferType* buffer, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t color);
};

