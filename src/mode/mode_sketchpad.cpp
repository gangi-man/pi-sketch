#include "mode_sketchpad.h"

#include "graphics/draw.h"
#include "mode_controller.h"
#include <stdio.h>


void ModeSketch::enterMode()
{
    fgBuffer()->clear(0x00);
    if (ModeController::getInstance()->shouldEraseBackBuffer()) {
        bgBuffer()->clear(m_backgroundColor);
        ModeController::getInstance()->setShouldEraseBackBuffer(false);
    }

    int16_t x, y;
    normalizePosition(m_cursorX, m_cursorY, x, y);
    bgBuffer()->setPixel(x, y, m_drawColor);
}


float ModeSketch::speedMultiplier()
{
    switch (ModeController::getInstance()->cursorSpeed()) {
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

void ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    float nextCursorX = m_cursorX + dx * speedMultiplier();
    float nextCursorY = m_cursorY + dy * speedMultiplier();
    
    int16_t x0, y0, x1, y1;
    normalizePosition(m_cursorX, m_cursorY, x0, y0);
    normalizePosition(nextCursorX, nextCursorY, x1, y1);

    if (bgBuffer()) {
        // bgBuffer()->setPixel(x, y, m_drawColor);
        Draw::line(bgBuffer(), x0, y0, x1, y1, m_drawColor);
    }

    m_cursorX = nextCursorX;
    m_cursorY = nextCursorY;

    if (enter) {
    }

    if (dismiss) {
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Option);
    }
}
