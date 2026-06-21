#pragma once
#include <stdint.h>


struct ModeCommonData {
    enum Mode {
        Sketch,
        Game,
        Option
    };
    
    static ModeCommonData* getInstance();

    ModeCommonData() : cursorSpeed(3), eraseDrawBuffer(false) { }

    uint8_t cursorSpeed;
    bool eraseDrawBuffer;

    Mode currentMode;
    Mode previousMode;
    Mode nextMode;
};

namespace ModeControl {
    
};
