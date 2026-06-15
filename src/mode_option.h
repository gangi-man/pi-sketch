#pragma once
#include "mode_base.h"
#include "pixel_data.h"


class ModeOption : public ModeBase {
public:
    struct ImagePosition {
        const PixelData* pixel_data;
        int16_t x;
        int16_t y;
    };

private:
    void drawOptionImage(const ImagePosition imagePosition, bool inverse=false);
    
public:
    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;

};
