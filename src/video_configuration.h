#pragma once
#include <stdint.h>
#include "buffer.h"

namespace Video {
    static inline constexpr uint16_t Width = 320;
    static inline constexpr uint16_t Height = 240;
}

using FrameBufferType = FrameBuffer<Video::Width, Video::Height>;
