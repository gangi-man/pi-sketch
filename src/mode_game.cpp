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




ModeBase::Mode ModeGame::update(int16_t dx, int16_t dy, bool enter, bool dismiss) {
    if (dx!=0)
        printf("%d\r\n", dx);
    
    return Mode::Game;
}
