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
    uint8_t m_backgroundColor;
    uint64_t m_lastBlinkTime;

    const Texture::Data &m_texture;
    FrameBufferType *m_buffer;
    
    std::function<void(void)> m_callback;
public:
    DisplayElement(const Texture::Data &texture, int16_t x, int16_t y, uint8_t background=0x00);

    void setBuffer(FrameBufferType* buffer) { m_buffer = buffer; }
    void setCallback(std::function<void(void)> callbak) { m_callback = callbak; }
    void setPosition(int16_t x, int16_t y);
    void setDirty() { m_dirty = true; }
    void setShow(bool show);
    void setInverse(bool inverse);
    void setBlink(bool blink);

    bool isOverlap(int16_t x, int16_t y);
    int32_t distance(int16_t x, int16_t y);
    void invokeCallback();

    void update();
};
