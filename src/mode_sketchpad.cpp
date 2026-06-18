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

void ModeSketch::normalizePosition(float fx, float fy, int16_t &ix, int16_t &iy)
{
    ix = fx;
    iy = fy;
    
    if (ix < 0)
        ix = 0;
    if (ix >= Video::Width)
        ix = Video::Width - 1;

    if (iy < 0)
        iy = 0;
    if (iy >= Video::Height)
        iy = Video::Height - 1;
}

ModeBase::Mode ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    float nextCursorX = m_cursorX + dx * speedMultiplier();
    float nextCursorY = m_cursorY + dy * speedMultiplier();
    
    int16_t x, y;
    normalizePosition(nextCursorX, nextCursorY, x, y);
    if (bgBuffer()) {
        bgBuffer()->setPixel(x, y, m_drawColor);
    }

    m_cursorX = nextCursorX;
    m_cursorY = nextCursorY;

    if (enter) {
    }

    if (dismiss) {
        printf("GO TO OPTION");
        return Mode::Option;
    }
    return Mode::Sketch;
}
