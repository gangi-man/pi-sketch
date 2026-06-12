#pragma once
#include <stdint.h>
#include "buffer.h"
#include "pixel_data.h"


template <int Height, int Width> class DrawGraphics {
public:
    static void putPixelData(FrameBuffer<Height, Width>* buffer,
                             const PixelData* pixelData,
                             int16_t xDstStart, int16_t yDstStart,
                             bool transparent=true);
};


template <int Height, int Width>
void DrawGraphics<Height, Width>::putPixelData(FrameBuffer<Height, Width>* buffer,
                                               const PixelData* pixelData,
                                               int16_t xDstStart, int16_t yDstStart,
                                               bool transparent)

{
    for (int16_t ySrc2=0; ySrc2<pixelData->height * 2; ySrc2++) {
        int16_t yDst = yDstStart + ySrc2;
        int16_t ySrc = ySrc2 / 2;
        if (yDst<0)
            continue;
        if (yDst>=Height)
            break;
            
        for (int16_t xSrc=0; xSrc<pixelData->width; xSrc++) {
            int16_t xDst = xDstStart + xSrc;
            if (xDst<0)
                continue;
            if (xDst>=Width)
                break;

            uint8_t color = pixelData->getPixel(xSrc, ySrc);
            if (transparent && color==0)
                continue;
            buffer->setPixel(xDst, yDst, color);
        }
    }
}
