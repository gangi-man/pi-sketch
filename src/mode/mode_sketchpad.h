#pragma once
#include "mode_base.h"
#include <stdint.h>


class ModeSketch : public ModeBase {
    float m_cursorX;
    float m_cursorY;

    static void normalizePosition(float fx, float fy, int16_t &ix, int16_t &iy);
    inline float speedMultiplier();

    uint8_t m_drawColor;
    uint8_t m_backgroundColor;

    void line(int16_t x0, int16_t y0, int16_t x1, int16_t y1);
    
public:
    ModeCommonData::Mode mode() override { return ModeCommonData::Mode::Sketch; }
    
    ModeSketch(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        ModeBase(fgBuffer, bgBuffer),
        m_cursorX(Video::Width/2),
        m_cursorY(Video::Height/2),
        m_drawColor(0xff),
        m_backgroundColor(0x03) { }

    void enterMode() override;
    ModeCommonData::Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
