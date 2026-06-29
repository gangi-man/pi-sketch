#pragma once
#include "project_configuration.h"
#include <stdint.h>


template<int WIDTH, int HEIGHT> class FrameBuffer {
    static bool gradation_table_init;
    static uint8_t gradation_table_x[WIDTH];
    static uint8_t gradation_table_y[HEIGHT];

    uint8_t m_buffer[HEIGHT][WIDTH];

public:
    static void initialize_gradation_table();
    
    FrameBuffer();
    inline void setPixel(uint16_t x, uint16_t y, uint8_t color);
    inline uint8_t getPixel(uint16_t x, uint16_t y);

    inline void copyScanline(uint8_t* scanline, uint16_t y, bool transparent=false);

    void clear(uint8_t color = 0x00);
};


template<int WIDTH, int HEIGHT>
bool FrameBuffer<WIDTH, HEIGHT>::gradation_table_init = false;

template<int WIDTH, int HEIGHT>
uint8_t FrameBuffer<WIDTH, HEIGHT>::gradation_table_x[WIDTH] = {};

template<int WIDTH, int HEIGHT>
uint8_t FrameBuffer<WIDTH, HEIGHT>::gradation_table_y[HEIGHT] = {};

template<int WIDTH, int HEIGHT>
void FrameBuffer<WIDTH, HEIGHT>::initialize_gradation_table()
{
    if (gradation_table_init)
        return;

    for (uint16_t x=0; x<WIDTH; x++)
        gradation_table_x[x] = 16 * x / WIDTH;
    for (uint16_t y=0; y<HEIGHT; y++)
        gradation_table_y[y] = 16 * y / HEIGHT;

    gradation_table_init = true;
}

template<int WIDTH, int HEIGHT>
FrameBuffer<WIDTH, HEIGHT>::FrameBuffer()
{
    clear(0x00);
}

template<int WIDTH, int HEIGHT>
void FrameBuffer<WIDTH, HEIGHT>::setPixel(uint16_t x, uint16_t y, uint8_t color)
{
    if ((x>=WIDTH) || (y>=HEIGHT))
        return;
    m_buffer[y][x] = color;
}

template<int WIDTH, int HEIGHT>
uint8_t FrameBuffer<WIDTH, HEIGHT>::getPixel(uint16_t x, uint16_t y)
{
    if ((x>=WIDTH) || (y>=HEIGHT))
        return 0x00;
    return m_buffer[y][x];
}

//
// If transparent is true, copyScanline treats 0x00 as a transparent pixel and doesn't change the existing color.
//
template<int WIDTH, int HEIGHT>
void FrameBuffer<WIDTH, HEIGHT>::copyScanline(uint8_t* scanline, uint16_t y, bool transparent)
{
    for (uint16_t x=0; x<WIDTH; x++) {
        if (transparent && m_buffer[y][x] == 0x00)
            scanline++;
        else
            *scanline++ = m_buffer[y][x];
    }
}

template<int WIDTH, int HEIGHT>
void FrameBuffer<WIDTH, HEIGHT>::clear(uint8_t color)
{
    for (uint16_t y=0; y<HEIGHT; y++)
        for (uint16_t x=0; x<WIDTH; x++)
            m_buffer[y][x] = color;
}


using FrameBufferType = FrameBuffer<Video::Width, Video::Height>;
