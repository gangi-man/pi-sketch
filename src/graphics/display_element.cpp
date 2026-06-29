#include "display_element.h"

#include "pico/stdlib.h"
#include <stdio.h>


DisplayElement::DisplayElement(const Texture::Data &texture, int16_t x, int16_t y, uint8_t background) :
    m_x(x),
    m_y(y),
    m_show(true),
    m_inverse(false),
    m_dirty(true),
    m_backgroundColor(background),
    m_lastBlinkTime(0),
    m_texture(texture)
{
}

void DisplayElement::update()
{
    if (m_lastBlinkTime != 0) {
        uint64_t diff = time_us_64() - m_lastBlinkTime;

        if ((diff < BlinkIntervalInUs) && m_show) {
            m_show = false;
            m_dirty = true;
        }
        if ((diff >= BlinkIntervalInUs) && !m_show) {
            m_show = true;
            m_dirty = true;
        }

        if (diff > BlinkIntervalInUs*2)
            m_lastBlinkTime = time_us_64();
    }
    
    if (m_dirty) {
        if (m_show)
            Texture::draw(m_buffer, m_texture, m_x, m_y, m_inverse, m_backgroundColor);
        else
            Texture::erase(m_buffer, m_texture, m_x, m_y, m_backgroundColor);
        m_dirty = false;
    }
}

void DisplayElement::setPosition(int16_t x, int16_t y)
{
    if (m_show) {
        Texture::erase(m_buffer, m_texture, m_x, m_y);
        Texture::draw(m_buffer, m_texture, x, y, m_inverse, m_backgroundColor);
        m_dirty = false;
    }
    m_x = x;
    m_y = y;
}

void DisplayElement::setShow(bool show)
{
    m_show = show;
    m_dirty = true;
}

void DisplayElement::setInverse(bool inverse)
{
    m_inverse = inverse;
    if (m_show)
        m_dirty = true;
}

void DisplayElement::setBlink(bool blink)
{
    if (blink) {
        if (m_lastBlinkTime != 0)
            return;

        m_lastBlinkTime = time_us_64();
        m_show = true;
    } else {
        if (m_lastBlinkTime == 0)
            return;

        m_lastBlinkTime = 0;
        m_show = true;
        m_dirty = true;
    }
}

bool DisplayElement::isOverlap(int16_t x, int16_t y)
{
    if ((m_x < x) && (x < m_x+m_texture.width) &&
        (m_y < y) && (y < m_y+m_texture.height))
        return true;

    return false;
}

int32_t DisplayElement::distance(int16_t x, int16_t y)
{
    int16_t cx = m_x + m_texture.width / 2;
    int16_t cy = m_y + m_texture.height /2;
    return (x-cx)*(x-cx) + (y-cy)*(y-cy);
}

void DisplayElement::invokeCallback()
{
    if (m_callback)
        m_callback();
}
