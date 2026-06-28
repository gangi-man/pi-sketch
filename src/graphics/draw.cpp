#include "draw.h"

#include <math.h>

inline void swap16_t(int16_t &a, int16_t &b) {
    int16_t tmp = a;
    a = b;
    b = tmp;
}

void Draw::line(FrameBufferType* buffer, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t color)
{
    if ((x0==x1) && (y0==y1))
        return;

    if (x0 > x1) {
        swap16_t(x0, x1);
        swap16_t(y0, y1);
    }

    float a = 2.0;
    if (x0 != x1)
        a = (y1-y0) / (x1-x0);
    if (fabs(a) <= 1.0) {
        for (int16_t x=x0; x<=x1; x++) {
            int16_t y = round(y0 + (x-x0) * a);
            buffer->setPixel(x, y, color);
        }
        return;
    }

    if (y0 > y1) {
        swap16_t(x0, x1);
        swap16_t(y0, y1);
    }
    
    a = 2.0;
    if (y0 != y1)
        a = (x1-x0) / (y1-y0);
    if (fabs(a) <= 1.0) {
        for (int16_t y=y0; y<=y1; y++) {
            int16_t x = round(x0 + (y-y0) * a);
            buffer->setPixel(x, y, color);
        }
        return;
    }
}
