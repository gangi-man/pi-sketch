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
    FrameBuffer<Video::Width, Video::Height>* m_fgBuffer;
    FrameBuffer<Video::Width, Video::Height>* m_bgBuffer;
    bool m_fgBufferOn;
    bool m_bgBufferOn;
    
protected:
    int16_t m_cursorX;
    int16_t m_cursorY;

public:
    ModeBase(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) :
        m_fgBuffer(fgBuffer),
        m_bgBuffer(bgBuffer),
        m_fgBufferOn(false),
        m_bgBufferOn(true) {}

    void initialize(FrameBuffer<Video::Width, Video::Height>* fgBuffer, FrameBuffer<Video::Width, Video::Height>* bgBuffer) {
        // m_fgBuffer = fgBuffer;
        // m_bgBuffer = bgBuffer;
    }

    FrameBuffer<Video::Width, Video::Height>* fgBuffer() { return m_fgBuffer; }
    FrameBuffer<Video::Width, Video::Height>* bgBuffer() { return m_bgBuffer; }

    bool isFgActive() { return m_fgBufferOn; }
    bool isBgActive() { return m_bgBufferOn; }

    virtual Mode mode() = 0;

    virtual void enterMode() = 0;
    virtual void exitMode() = 0;
    virtual Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) = 0;
};
