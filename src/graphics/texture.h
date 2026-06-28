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
              bool inverse=false,
              uint8_t backgroundColor=0x00);

    void erase(FrameBufferType* buffer,
               Data& data,
               int16_t startX,
               int16_t startY,
               uint8_t backgroundColor=0x00);
};
