#pragma once
#include <stdint.h>
#include "video_configuration.h"
#include "buffer.h"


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
    
protected:
    /*
    int16_t m_cursorX;
    int16_t m_cursorY;
    */

public:
    ModeBase(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
        m_fgBuffer(fgBuffer),
        m_bgBuffer(bgBuffer),
        m_fgBufferOn(false),
        m_bgBufferOn(true) {}

    void initialize(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) {
        // m_fgBuffer = fgBuffer;
        // m_bgBuffer = bgBuffer;
    }

    FrameBufferType* fgBuffer() { return m_fgBuffer; }
    FrameBufferType* bgBuffer() { return m_bgBuffer; }

    bool isFgActive() { return m_fgBufferOn; }
    bool isBgActive() { return m_bgBufferOn; }

    virtual Mode mode() = 0;

    virtual void enterMode() = 0;
    virtual void exitMode() = 0;
    virtual Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) = 0;
};
