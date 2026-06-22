#include "mode_sketchpad.h"
#include "mode_controller.h"
#include "draw_graphics.h"

#include <stdio.h>
#include <math.h>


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

inline void swap16_t(int16_t &a, int16_t &b) {
    int16_t tmp = a;
    a = b;
    b = tmp;
}

void ModeSketch::line(int16_t x0, int16_t y0, int16_t x1, int16_t y1) // FIXME! this implmentation is too naive.
{
    if ((x0==x1) && (y0==y1))
        return;

    if (x0 > x1) {
        swap16_t(x0, x1);
        swap16_t(y0, y1);
    }

    float a = 2.0;
    if (x0 != x1)
        a = (y1-y0) / (x1-x0);
    if (fabs(a) <= 1.0) {
        for (int16_t x=x0; x<=x1; x++) {
            int16_t y = round(y0 + (x-x0) * a);
            bgBuffer()->setPixel(x, y, m_drawColor);
        }
        return;
    }

    if (y0 > y1) {
        swap16_t(x0, x1);
        swap16_t(y0, y1);
    }
    
    a = 2.0;
    if (y0 != y1)
        a = (x1-x0) / (y1-y0);
    if (fabs(a) <= 1.0) {
        for (int16_t y=y0; y<=y1; y++) {
            int16_t x = round(x0 + (y-y0) * a);
            bgBuffer()->setPixel(x, y, m_drawColor);
        }
        return;
    }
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

ModeCommonData::Mode ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    float nextCursorX = m_cursorX + dx * speedMultiplier();
    float nextCursorY = m_cursorY + dy * speedMultiplier();
    
    int16_t x0, y0, x1, y1;
    normalizePosition(m_cursorX, m_cursorY, x0, y0);
    normalizePosition(nextCursorX, nextCursorY, x1, y1);

    if (bgBuffer()) {
        // bgBuffer()->setPixel(x, y, m_drawColor);
        line(x0, y0, x1, y1);
    }

    m_cursorX = nextCursorX;
    m_cursorY = nextCursorY;

    if (enter) {
    }

    if (dismiss) {
        ModeController::getInstance()->setNextMode(ModeCommonData::Mode::Option);
        return ModeCommonData::Mode::Option;
    }
    return ModeCommonData::Mode::Sketch;
}
