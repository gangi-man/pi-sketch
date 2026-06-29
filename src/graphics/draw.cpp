#include "draw.h"

#include <math.h>

inline void swap16_t(int16_t &a, int16_t &b) {
    int16_t tmp = a;
    a = b;
    b = tmp;
}
void Draw::line(FrameBufferType* buffer, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t color)
{
    bool steep = (abs(y1 - y0) > abs(x1 - x0));

    if (steep) {
        swap16_t(x0, y0);
        swap16_t(x1, y1);
    }
    if (x0 > x1) {
        swap16_t(x0, x1);
        swap16_t(y0, y1);
    }

    int16_t dx = x1 - x0;
    int16_t dy = abs(y1 - y0);
    int16_t yStep = (y1 > y0) ? 1 : -1;
    int16_t diff = dx / 2;

    int16_t y = y0;
    for (int16_t x=x0; x<=x1; x++) {
        if (steep)
            buffer->setPixel(y, x, color);
        else
            buffer->setPixel(x, y, color);

        diff = diff - dy;
        if (diff < 0) {
            y += yStep;
            diff += dx;
        }
    }
}
