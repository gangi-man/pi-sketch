#pragma once
#include "mode_base.h"


class ModeGame : public ModeBase {
public:
    struct Stage {
        uint16_t width;
        uint16_t height;
        
        uint16_t startX;
        uint16_t startY;
        uint16_t goalX;
        uint16_t goalY;
        
        uint16_t dataLength;
        uint8_t* compressedData;
    };

private:
    float m_cursorX;
    float m_cursorY;

    static void normalizePosition(float fx, float fy, int16_t &ix, int16_t &iy);

    void expandStage(const Stage& stage);
    
public:
    Mode mode() override { return Mode::Game; }

    ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        ModeBase(fgBuffer, bgBuffer)
        {}

    ModeBase::Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
