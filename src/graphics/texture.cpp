#include "texture.h"
#include <stdio.h>


void Texture::draw(FrameBufferType* buffer, Data& data, int16_t startX, int16_t startY, bool transparent, bool inverse)
{
    int point = 0;
    
    uint16_t index =0;
    while (index < data.dataLength) {
        uint8_t header = data.compressedData[index++];
#if 0
        if (true) {
            printf("(%3d) 0x%02x ", index, header);

            if (header <= 127) {
                uint8_t len = header+1;                
                printf(" L:%d \r\n", len);
            } else {
                uint8_t len = ~header + 2;
                printf(" C:%d\r\n", len);
            }
        }
#endif

        if (header <= 127) {
            uint8_t literalLength = header+1;
            
            for (uint16_t i=0; i<literalLength; i++) {
                int16_t x = point % data.width  + startX;
                int16_t y = point / data.width + startY;
                uint8_t color = data.compressedData[index++];

                //printf("L %02x\r\n", color);
                buffer->setPixel(x, y, color);
                point++;
            }
        } else {
            uint8_t compressedLength = ~header + 2;
            uint8_t color = data.compressedData[index++];
            //printf("C %02x (%d) h%02x\r\n", color, compressedLength, header);

            for (uint16_t i=0; i<compressedLength; i++) {
                int16_t x = point % data.width + startX;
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
