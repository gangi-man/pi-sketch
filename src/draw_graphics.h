#pragma once
#include "buffer.h"
#include "pixel_data.h"


template <int Height, int Width> class DrawGraphics {
public:
    static void putPixelData(FrameBuffer<Height, Width>* buffer, const PixelData* pixelData) {}
};
