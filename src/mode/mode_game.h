#pragma once
#include "mode_base.h"
#include "graphics/display_element.h"


class ModeGame : public ModeBase {
public:
    /*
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
    */

    struct Stage {
        uint16_t startX;
        uint16_t startY;
        uint16_t goalX;
        uint16_t goalY;
        Texture::Data texture;
    };

    enum Status {
        None,
        Playing,
        Failed,
        Cleared
    };

private:
    static const uint8_t MyPositionColor = 0xfc;

    int16_t m_cursorX;
    int16_t m_cursorY;

    Status m_status;
    int16_t m_stage;

    DisplayElement m_displayGood;
    DisplayElement m_displayFailed;

    void normalizePosition();

    void expandStage();
    void gameCheck();
    void updatePosition(int16_t dx, int16_t dy);

public:
    ModeBase::Mode mode() override { return ModeBase::Mode::Game; }

    ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer);

    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
    void enterMode() override;
};
