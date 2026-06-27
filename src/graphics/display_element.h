#pragma once
#include "texture.h"

#include "frame_buffer.h"
#include <functional>
#include <stdint.h>


class DisplayElement {
    static const uint64_t BlinkIntervalInUs = 500 * 1000;
    
    int16_t m_x;
    int16_t m_y;

    bool m_show;
    bool m_inverse;
    bool m_dirty;
    uint64_t m_lastBlinkTime;

    Texture::Data &m_texture;
    FrameBufferType *m_buffer;
    
    std::function<void(void)> m_callback;
public:
    DisplayElement(Texture::Data &texture, FrameBufferType* buffer, int16_t x, int16_t y);

    void setPosition(int16_t x, int16_t y);
    void setShow(bool show);
    void setInverse(bool inverse);
    void setBlink(bool blink);

    void update();
};
