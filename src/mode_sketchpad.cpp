#include "mode_sketchpad.h"

void ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    m_cursorX += dx;
    m_cursorY += dy;

    if (m_cursorX < 0)
        m_cursorX = 0;
    if (m_cursorX >= Video::Width)
        m_cursorX = Video::Width;

    if (bgBuffer())
        bgBuffer()->setPixel(m_cursorX, m_cursorY, 0xff);
}
