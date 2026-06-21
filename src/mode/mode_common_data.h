#pragma once
#include <stdint.h>


struct ModeCommonData {
    static ModeCommonData* getInstance();

    ModeCommonData() : cursorSpeed(3), eraseDrawBuffer(false) { }

    uint8_t cursorSpeed;
    bool eraseDrawBuffer;
};
