#pragma once
#include <stdint.h>
#include <functional>
#include "mode_base.h"
#include "pixel_data.h"


class ModeOption : public ModeBase {
public:
    static const uint64_t BlinkIntervalUS = 500*1000;
    
    struct DisplayElement {
        const PixelData* pixel_data;
        int16_t x;
        int16_t y;

        bool inverse;
        bool blink;
        bool drawn;

        std::function<ModeCommonData::Mode(void)> callback;
    };

    int16_t m_cursorX;
    int16_t m_cursorY;

    ModeCommonData::Mode m_displayMode;

private:
    int64_t m_blinkTime;
    
    void drawOptionImage(DisplayElement& imagePosition, bool blinkUpdate, bool blinkState);
    void updateScreen();

    bool checkOverlap(DisplayElement& imagePosition, uint16_t x, uint16_t y, bool enterButton);
    ModeCommonData::Mode updateOverlap(bool enterButton);
    void setSpeed(uint8_t speed);
    
public:
    ModeOption(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        ModeBase(fgBuffer, bgBuffer),
        m_displayMode(ModeCommonData::Mode::Sketch) { }
    
    ModeCommonData::Mode mode() override { return ModeCommonData::Mode::Option; }
        
    ModeCommonData::Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
    void enterMode() override;
};
