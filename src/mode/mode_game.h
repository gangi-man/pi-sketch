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
    int16_t m_cursorX;
    int16_t m_cursorY;

    void normalizePosition();

    void expandStage(const Stage& stage);
    void check();
    
public:
    ModeCommonData::Mode mode() override { return ModeCommonData::Mode::Game; }

    ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        ModeBase(fgBuffer, bgBuffer)
        {}

    ModeCommonData::Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
    void enterMode() override {}
};
