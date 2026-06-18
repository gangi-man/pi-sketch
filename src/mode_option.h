#pragma once
#include <stdint.h>
#include <functional>
#include "mode_base.h"
#include "pixel_data.h"


class ModeOption : public ModeBase {
public:
    static const uint64_t BlinkIntervalUS = 500*1000;
    
    struct ImagePosition {
        const PixelData* pixel_data;
        int16_t x;
        int16_t y;

        bool inverse;
        bool blink;
        bool drawn;

        std::function<ModeBase::Mode(void)> callback;
    };

    int16_t cursorX;
    int16_t cursorY;

    uint8_t m_speed;
    Mode m_displayMode;

private:

    
    int64_t m_blinkTime;
    
    void drawOptionImage(ImagePosition& imagePosition, bool blinkUpdate, bool blinkState);
    void updateScreen();

    bool checkOverlap(ImagePosition& imagePosition, uint16_t x, uint16_t y, bool enterButton);
    ModeBase::Mode updateOverlap(bool enterButton);
    void setSpeed(uint8_t speed);
    
public:
    ModeOption(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) : ModeBase(fgBuffer, bgBuffer),
                                                                                                                         m_speed(3),
                                                                                                                         m_displayMode(Mode::Sketch) { }
    // ModeOption() : m_speed(3), m_displayMode(Mode::Sketch) { }
    
    Mode mode() override { return Mode::Option; }
        
    void enterMode() override;
    void exitMode() override {}
    Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
