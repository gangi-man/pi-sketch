#pragma once
#include <stdint.h>
#include "buffer.h"
#include "pixel_data.h"


template <int Height, int Width> class DrawGraphics {
public:
    static void putPixelData(FrameBuffer<Height, Width>* buffer,
                             const PixelData* pixelData,
                             int16_t x, int16_t y,
                             bool transparent=true);
};


template <int Height, int Width>
void DrawGraphics<Height, Width>::putPixelData(FrameBuffer<Height, Width>* buffer,
                                               const PixelData* pixelData,
                                               int16_t xStart, int16_t yStart,
                                               bool transparent)

{
    for (int16_t yIndex=0; yIndex<pixelData->height; yIndex++) {
        int16_t y = yStart + yIndex;
        if (y<0)
            continue;
        if (y>=Height)
            break;
            
        for (int16_t xIndex=0; xIndex<pixelData->width; xIndex++) {
            int16_t x = xStart + xIndex;
            if (x<0)
                continue;
            if (x>=Width)
                break;


            uint8_t color = pixelData->getPixel(xIndex, yIndex);
            if (transparent && color==0)
                continue;
            buffer->setPixel(x, y, color);
        }
    }
}
