#pragma once
#include "mode_base.h"


class ModeController {
    static constexpr uint8_t CursorSpeedMin = 1;
    static constexpr uint8_t CursorSpeedMax = 5;
    
    uint8_t m_cursorSpeed;

    //bool m_shouldEraseFrontBuffer;
    //bool m_shouldEraseBackBuffer;
    bool m_shouldReset;

    ModeBase::Mode m_currentMode;
    ModeBase::Mode m_previousMode;
    ModeBase::Mode m_nextMode;
    
public:
    static ModeController* getInstance();
    static ModeBase* modeToPointer(ModeBase::Mode mode);

    ModeController();

    //bool shouldEraseFrontBuffer() { return m_shouldEraseFrontBuffer; }
    //bool shouldEraseBackBuffer() { return m_shouldEraseBackBuffer; }

    // void setShouldEraseFrontBuffer(bool erase) { m_shouldEraseFrontBuffer = erase; }
    // void setShouldEraseBackBuffer(bool erase) { m_shouldEraseBackBuffer = erase; }
    bool shouldReset() { return m_shouldReset; }
    void setShouldReset(bool reset) { m_shouldReset = reset; }

    uint8_t cursorSpeed() { return m_cursorSpeed; }
    void setCursorSpeed(uint8_t speed) {
        m_cursorSpeed = speed;
        if (m_cursorSpeed < CursorSpeedMin)
            m_cursorSpeed = CursorSpeedMin;
        if (m_cursorSpeed > CursorSpeedMax)
            m_cursorSpeed = CursorSpeedMax;
    }

    ModeBase* updateMode();
    void setNextMode(ModeBase::Mode nextMode) { m_nextMode = nextMode; }
    ModeBase::Mode currentMode() { return m_currentMode; }
    ModeBase::Mode previousMode() { return m_previousMode; }
    ModeBase::Mode nextMode() { return m_nextMode; }
};
