#pragma once
#include "texture.h"
#include "frame_buffer.h"
#include <functional>


class DisplayElement {
    int16_t m_x;
    int16_t m_y;

    bool m_show;
    bool m_inverse;
    bool m_dirty;
    bool m_blink;

    Texture::Data &m_texture;
    FrameBufferType *m_buffer;
    
    std::function<void(void)> m_callback;
public:
    DisplayElement(Texture::Data &texture, FrameBufferType* buffer, int16_t x, int16_t y);

    void setPosition(int16_t x, int16_t y);
    void setInverse(bool inverse);
    void setBlink(bool blink);

    void update();
};

