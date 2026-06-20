#include "mode_game.h"
#include "mode_game_data.h"

#include <stdio.h>

uint8_t xdata[] = {0, 1, 2, 3, 4, 5};

ModeGame::Stage MyStage {
    .width = 16,
    .height = 16,
    .dataLength = 6,
    .compressedData = xdata,
};

void ModeGame::expandStage(const ModeGame::Stage& stage)
{
    uint16_t x = 0;
    uint16_t y = 0;
    for (int i=0; i<stage.dataLength; i++) {
        uint8_t color = stage.compressedData[2*i];
        uint8_t length = stage.compressedData[2*i+1];

        for (int j=0; j<length; j++) {
            bgBuffer()->setPixel(x, y, color);
            if (++x>=Video::Width) {
                x=0;
                y++;
            }
        }
    }
}

ModeBase::Mode ModeGame::update(int16_t dx, int16_t dy, bool enter, bool dismiss) {
    static bool done = false;
    if (!done) {
        printf("EXPAND!!!!!\r\n");
        expandStage(stage1);
        done = true;
    }
    
    if (dx!=0)
        printf("%d\r\n", dx);
    
    return Mode::Game;
}
