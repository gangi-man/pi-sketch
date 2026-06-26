#pragma once
#include "mode_base.h"
#include "graphics/display_element.h"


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

    DisplayElement m_displayGood;
    DisplayElement m_displayFailed;

    void normalizePosition();

    void expandStage(const Stage& stage);
    void check();
    
public:
    ModeBase::Mode mode() override { return ModeBase::Mode::Game; }

    ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer);

    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
    void enterMode() override;
};
