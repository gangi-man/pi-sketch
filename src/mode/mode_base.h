#pragma once
#include "graphics/frame_buffer.h"
#include "mode_common_data.h"

#include <stdint.h>
#include <stdio.h>

class ModeBase {
public:
    enum Mode {
        None,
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

    virtual ModeBase::Mode mode() = 0;

    virtual void enterMode() = 0;
    virtual void update(int16_t dx, int16_t dy, bool enter, bool dismiss) = 0;
};
