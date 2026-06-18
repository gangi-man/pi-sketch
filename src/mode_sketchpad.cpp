#include "mode_sketchpad.h"
#include "draw_graphics.h"

#include <stdio.h>


void ModeSketch::enterMode()
{
    fgBuffer()->clear(0x00);
    if (GlobalState::getInstance()->eraseDrawBuffer) {
        bgBuffer()->clear(m_backgroundColor);
        GlobalState::getInstance()->eraseDrawBuffer = false;
    }
}

float ModeSketch::speedMultiplier()
{
    switch (GlobalState::getInstance()->cursorSpeed) {
    case 1:
        return 0.3;
    case 2:
        return 0.6;
    case 3:
        return 1.0;
    case 4:
        return 1.6;
    case 5:
        return 2.0;
    default:
        return 1.0;
    }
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
    m_cursorX += dx * speedMultiplier();
    m_cursorY += dy * speedMultiplier();
    
    int16_t x, y;
    normalizePosition(x, y);
    if (bgBuffer()) {
        bgBuffer()->setPixel(x, y, m_drawColor);
    }

    if (enter) {
    }

    if (dismiss) {
        printf("GO TO OPTION");
        return Mode::Option;
    }
    return Mode::Sketch;
}
