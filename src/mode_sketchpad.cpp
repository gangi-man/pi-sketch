#include "mode_sketchpad.h"

void ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    m_cursorX += dx;
    m_cursorY += dy;

    if (fgBuffer())
        fgBuffer()->setPixel(m_cursorX, m_cursorY, 0xff);
}
