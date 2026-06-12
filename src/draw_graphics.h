#pragma once
#include <stdint.h>
#include "buffer.h"
#include "pixel_data.h"


template <int Height, int Width> class DrawGraphics {
public:
    static void putPixelData(FrameBuffer<Height, Width>* buffer,
                             const PixelData* pixelData,
                             int16_t xDest, int16_t yDest,
                             bool transparent=true);
};


template <int Height, int Width>
void DrawGraphics<Height, Width>::putPixelData(FrameBuffer<Height, Width>* buffer,
                                               const PixelData* pixelData,
                                               int16_t xDestStart, int16_t yDestStart,
                                               bool transparent)

{
    for (int16_t ySrc=0; ySrc<pixelData->height; ySrc++) {
        int16_t y = yDestStart + ySrc;
        if (y<0)
            continue;
        if (y>=Height)
            break;
            
        for (int16_t xSrc=0; xSrc<pixelData->width; xSrc++) {
            int16_t x = xDestStart + xSrc;
            if (x<0)
                continue;
            if (x>=Width)
                break;

            uint8_t color = pixelData->getPixel(xSrc, ySrc);
            if (transparent && color==0)
                continue;
            buffer->setPixel(x, y, color);
        }
    }
}
