#include "mode_controller.h"
#include "frame_buffer.h"

ModeController ModeControllerInstance;

ModeController* ModeController::getInstance()
{
    return &ModeCongtrollerInstance;
}


ModeController::ModeController()
    : m_cursorSpeed(3),
      m_eraseDrawBuffer(false),
      m_currentMode(ModeCommonData::Mode::Sketch),
      m_previousMode(ModeCommonData::Mode::Sketch),
      m_nextMode(ModeCommonData::Mode::None)
{
}
