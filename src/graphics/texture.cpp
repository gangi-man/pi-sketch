#include "texture.h"


void Texture::draw(FrameBufferType* buffer, Data& data, int16_t startX, int16_t startY, bool transparent, bool inverse)
{
    int point = 0;
    
    uint16_t index =0;
    while (index < data.dataLength) {
        uint8_t header = data.compressedData[index++];

        if (header <=127) {
            uint8_t literalLength = header+1;
            
            for (uint16_t i=0; i<literalLength; i++) {
                int16_t x = point % data.width  + startX;
                int16_t y = point / data.width + startY;
                uint8_t color = data.compressedData[index++];

                buffer->setPixel(x, y, color);
                point++;
            }
        } else {
            uint8_t compressedLength = ~header + 2;
            uint8_t color = data.compressedData[index++];

            for (uint16_t i=0; i<compressedLength; i++) {
                int16_t x = point % data.width % startX;
                int16_t y = point / data.width + startY;

                buffer->setPixel(x, y, color);
                point++;
            }
        }
    }
}

void Texture::erase(FrameBufferType* buffer, Data& data, int16_t startX, int16_t startY, uint8_t clearColor)
{
}
