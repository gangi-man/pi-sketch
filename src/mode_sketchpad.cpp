#include "mode_sketchpad.h"
#include "draw_graphics.h"

#include <stdio.h>


void ModeSketch::enterMode()
{
    fgBuffer()->clear(0x00);
}

void ModeSketch::normalizePosition(int16_t &x, int16_t &y)
{
    if (m_cursorX < 0)
        m_cursorX = 0;
    if (m_cursorX >= Video::Width)
        m_cursorX = Video::Width - 1;

    if (m_cursorY < 0)
        m_cursorY = 0;
    if (m_cursorY >= Video::Height)
        m_cursorY = Video::Height - 1;

    x = m_cursorX;
    y = m_cursorY;
}

ModeBase::Mode ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    m_cursorX += dx;
    m_cursorY += dy;
    
    int16_t x, y;
    normalizePosition(x, y);
    if (bgBuffer()) {
        bgBuffer()->setPixel(x, y, 0xff);
    }

    if (enter) {
    }

    if (dismiss) {
        printf("GO TO OPTION");
        return Mode::Option;
    }
    return Mode::Sketch;
}
