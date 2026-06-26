#pragma once
#include <stdint.h>
#include "graphics/frame_buffer.h"
#include "pixel_data.h"


template <int Width, int Height> class DrawGraphics {
public:
    static void putPixelData(FrameBuffer<Width, Height>* buffer,
                             const PixelData* pixelData,
                             int16_t xDstStart,
                             int16_t yDstStart,
                             bool transparent=true,
                             bool inverse=false);

    static void erasePixelData(FrameBuffer<Width, Height> * buffer,
                               const PixelData* pixelData,
                               int16_t xDstStart,
                               int16_t yDstStart,
                               uint8_t clearColor=0x00);
};


template <int Width, int Height>
void DrawGraphics<Width, Height>::putPixelData(FrameBuffer<Width, Height>* buffer,
                                               const PixelData* pixelData,
                                               int16_t xDstStart,
                                               int16_t yDstStart,
                                               bool transparent,
                                               bool inverse)
{
    for (int16_t ySrc=0; ySrc<pixelData->height; ySrc++) {
        int16_t yDst = yDstStart + ySrc;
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
            if (inverse) {
                color = ~color;
                if (color == 0)
                    color = 0x25;
            }

            buffer->setPixel(xDst, yDst, color);
        }
    }
}

template <int Width, int Height>
void DrawGraphics<Width, Height>::erasePixelData(FrameBuffer<Width, Height> * buffer,
                                                 const PixelData* pixelData,
                                                 int16_t xDstStart,
                                                 int16_t yDstStart,
                                                 uint8_t clearColor)
{
    for (int16_t ySrc=0; ySrc<pixelData->height; ySrc++) {
        int16_t yDst = yDstStart + ySrc;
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

            buffer->setPixel(xDst, yDst, clearColor);            
        }
    }
}
