#pragma once
#include <stdint.h>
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
    };

    int16_t cursorX;
    int16_t cursorY;

    uint8_t m_speed;
    Mode m_currentMode;

private:
    int64_t m_blinkTime;
    
    void drawOptionImage(ImagePosition& imagePosition, bool blinkUpdate, bool blinkState);
    void updateScreen();

    bool checkOverlap(ImagePosition& imagePosition, uint16_t x, uint16_t y);
    void updateOverlap();
    
public:
    ModeOption() : m_speed(3), m_currentMode(Mode::Sketch) { }
    
    Mode mode() override { return Mode::Option; }
        
    void enterMode() override;
    void exitMode() override {}
    Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
