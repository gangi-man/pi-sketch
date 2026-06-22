#pragma once
#include "mode_common_data.h"
#include "mode_base.h"


class ModeController {
    static constexpr uint8_t CursorSpeedMin = 1;
    static constexpr uint8_t CursorSpeedMax = 5;
    
    uint8_t m_cursorSpeed;

    bool m_shouldEraseFrontBuffer;
    bool m_shouldEraseBackBuffer;

    ModeCommonData::Mode m_currentMode;
    ModeCommonData::Mode m_previousMode;
    ModeCommonData::Mode m_nextMode;
    
public:
    static ModeController* getInstance();
    static ModeBase* modeToPointer(ModeCommonData::Mode mode);

    ModeController();

    bool shouldEraseFrontBuffer() { return m_shouldEraseFrontBuffer; }
    bool shouldEraseBackBuffer() { return m_shouldEraseBackBuffer; }

    void setShouldEraseFrontBuffer(bool erase) { m_shouldEraseFrontBuffer = erase; }
    void setShouldEraseBackBuffer(bool erase) { m_shouldEraseBackBuffer = erase; }

    uint8_t cursorSpeed() { return m_cursorSpeed; }
    void setCursorSpeed(uint8_t speed) {
        m_cursorSpeed = speed;
        if (m_cursorSpeed < CursorSpeedMin)
            m_cursorSpeed = CursorSpeedMin;
        if (m_cursorSpeed > CursorSpeedMax)
            m_cursorSpeed = CursorSpeedMax;
    }

    ModeBase* updateMode();
    void setNextMode(ModeCommonData::Mode nextMode) { m_nextMode = nextMode; }
    ModeCommonData::Mode currentMode() { return m_currentMode; }
    ModeCommonData::Mode previousMode() { return m_previousMode; }
    ModeCommonData::Mode nextMode() { return m_nextMode; }
};
