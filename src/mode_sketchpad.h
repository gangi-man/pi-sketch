#pragma once
#include "mode_base.h"
#include <stdint.h>


class ModeSketch : public ModeBase {
    float m_cursorX;
    float m_cursorY;

    void normalizePosition(int16_t &x, int16_t &y);
    
public:
    ModeSketch(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        ModeBase(fgBuffer, bgBuffer),
        m_cursorX(Video::Width/2),
        m_cursorY(Video::Height/2)    { }
    
    Mode mode() override { return Mode::Sketch; }

    //void initialize(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) override;
    
    void enterMode() override { fgBuffer()->clear(0x00); }
    void exitMode() override { }
    Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
