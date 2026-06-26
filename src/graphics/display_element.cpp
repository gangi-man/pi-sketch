#include "display_element.h"


DisplayElement::DisplayElement(Texture::Data &texture, FrameBufferType* buffer, int16_t x, int16_t y) :
    m_x(x),
    m_y(y),
    m_show(true),
    m_inverse(false),
    m_dirty(true),
    m_blink(false),
    m_texture(texture),
    m_buffer(buffer)
{
    
}

void DisplayElement::update()
{
    if (m_dirty) {
        if (m_show) {
            Texture::draw(m_buffer, m_texture, m_x, m_y, m_inverse);
        } else {
            Texture::erase(m_buffer, m_texture, m_x, m_y, m_inverse);
        }
        m_dirty = false;
    }
}
