#pragma once
#include <stdint.h>
#include "frame_buffer.h"


namespace Video {
    static inline constexpr uint16_t Width = 320;
    static inline constexpr uint16_t Height = 240;
}

using FrameBufferType = FrameBuffer<Video::Width, Video::Height>;


struct GlobalState {
    static GlobalState* getInstance();

    GlobalState() : cursorSpeed(3), eraseDrawBuffer(false) { }

    uint8_t cursorSpeed;
    bool eraseDrawBuffer;
};
