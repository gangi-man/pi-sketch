#include "texture.h"

#include <stdio.h>


inline uint8_t inverseColor(uint8_t color)
{
    if (color == 0) // transparent
        return 0;
    
    color = ~color;
    if (color == 0)
        color = 0x25;
    return color;
}


void Texture::draw(FrameBufferType* buffer, const Data& data, int16_t startX, int16_t startY, bool inverse, uint8_t backgroundColor)
{
    int point = 0;
    
    uint16_t index =0;
    while (index < data.dataLength) {
        uint8_t header = data.compressedData[index++];
        if (header <= 127) {
            uint8_t literalLength = header+1;
            
            for (uint16_t i=0; i<literalLength; i++) {
                int16_t x = point % data.width  + startX;
                int16_t y = point / data.width + startY;
                uint8_t color = data.compressedData[index++];
                if (inverse)
                    color = inverseColor(color);

                //printf("L %02x\r\n", color);
                if (color)
                    buffer->setPixel(x, y, color);
                else if(backgroundColor)
                    buffer->setPixel(x, y, backgroundColor);
                point++;
            }
        } else {
            uint8_t compressedLength = ~header + 2;
            uint8_t color = data.compressedData[index++];
            if (inverse)
                color = inverseColor(color);

            //printf("C %02x (%d) h%02x\r\n", color, compressedLength, header);

            for (uint16_t i=0; i<compressedLength; i++) {
                int16_t x = point % data.width + startX;
                int16_t y = point / data.width + startY;

                if (color)
                    buffer->setPixel(x, y, color);
                else if (backgroundColor)
                    buffer->setPixel(x, y, backgroundColor);
                point++;
            }
        }
    }
}

void Texture::erase(FrameBufferType* buffer, const Data& data, int16_t startX, int16_t startY, uint8_t backgroundColor)
{
    for (int16_t y=0; y<data.height; y++)
        for (int16_t x=0; x<data.width; x++) {
            if (buffer->getPixel(startX+x, startY+y) != 0)
                buffer->setPixel(startX+x, startY+y, backgroundColor);
        }
}
