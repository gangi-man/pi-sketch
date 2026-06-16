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

private:
    int64_t m_blinkTime;
    
    void drawOptionImage(ImagePosition& imagePosition, bool blinkUpdate, bool blinkState);
    void updateScreen();

    bool checkOverlap(ImagePosition& imagePosition, uint16_t x, uint16_t y);
    void updateOverlap();
    
public:
    void enterMode() override;
    void exitMode() override {}
    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
