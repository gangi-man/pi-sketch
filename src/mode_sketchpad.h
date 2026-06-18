#pragma once
#include "mode_base.h"


class ModeSketch : public ModeBase {
    /*
    flaot m_cursorX;
    float m_cursorY;
    */
    
public:
    ModeSketch(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) : ModeBase(fgBuffer, bgBuffer) { }
    
    Mode mode() override { return Mode::Sketch; }

    //void initialize(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) override;
    
    void enterMode() override { fgBuffer()->clear(0x00); }
    void exitMode() override { }
    Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
