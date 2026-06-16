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

private:
    int64_t m_blinkTime;
    
    void drawOptionImage(ImagePosition& imagePosition, bool blinkUpdate, bool blinkState);
    void updateScreen();
    
public:
    void enterMode() override;
    void exitMode() override {}
    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
