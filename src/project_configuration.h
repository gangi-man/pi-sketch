#pragma once
#include <stdint.h>


namespace Video {
    static inline constexpr uint16_t Width = 320;
    static inline constexpr uint16_t Height = 240;
}

#if 0
struct GlobalState {
    static GlobalState* getInstance();

    GlobalState() : cursorSpeed(3), eraseDrawBuffer(false) { }

    uint8_t cursorSpeed;
    bool eraseDrawBuffer;
};
#endif
