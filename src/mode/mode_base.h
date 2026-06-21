#pragma once
#include <stdint.h>
#include "video_configuration.h"
#include "frame_buffer.h"


class ModeBase {
public:
    enum Mode {
        Sketch,
        Game,
        Option
    };

private:
    FrameBufferType* m_fgBuffer;
    FrameBufferType* m_bgBuffer;
    bool m_fgBufferOn;
    bool m_bgBufferOn;
    
public:
    ModeBase(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        m_fgBuffer(fgBuffer),
        m_bgBuffer(bgBuffer),
        m_fgBufferOn(false),
        m_bgBufferOn(true) {}

    FrameBufferType* fgBuffer() { return m_fgBuffer; }
    FrameBufferType* bgBuffer() { return m_bgBuffer; }

    virtual Mode mode() = 0;

    // virtual void enterMode() = 0;
    // virtual void exitMode() = 0;
    virtual Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) = 0;
};
