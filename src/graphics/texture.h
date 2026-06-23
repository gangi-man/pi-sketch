#pragma once
#include "frame_buffer.h"


namespace Texture{
    struct Data {
        int16_t width;
        int16_t height;
        uint16_t dataLength;
        uint8_t* compressedData;
    };

    void draw(FrameBufferType* buffer,
              Data &data,
              int16_t startX,
              int16_t startY,
              bool transparent=true,
              bool inverse=false);

    void erase(FrameBufferType* buffer,
               Data& data,
               int16_t startX,
               int16_t startY,
               uint8_t clearColor=0x00);
};
