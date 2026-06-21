#pragma once
#include "mode_common_data.h"
#include "mode_base.h"


class ModeController {
    uint8_t m_cursorSpeed;
    bool m_eraseDrawBuffer;

    Mode m_currentMode;
    Mode m_previousMode;
    Mode m_nextMode;
    
public:
    static ModeController* getInstance();
    
    ModeController();

};
