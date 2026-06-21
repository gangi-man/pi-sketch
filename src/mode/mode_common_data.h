#pragma once
#include <stdint.h>


struct ModeCommonData {
    enum Mode {
        None,
        Sketch,
        Game,
        Option
    };

#if 1
    //static ModeCommonData* getInstance();

    //ModeCommonData();

    uint8_t cursorSpeed;
    bool eraseDrawBuffer;

    Mode currentMode;
    Mode previousMode;
    Mode nextMode;

    // ModeBase* updateMode();
#endif
};
