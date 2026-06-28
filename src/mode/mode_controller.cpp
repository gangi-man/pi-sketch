#include "mode_controller.h"

#include "graphics/frame_buffer.h"
#include "mode_game.h"
#include "mode_option.h"
#include "mode_sketchpad.h"


FrameBufferType FrameBufferFront;
FrameBufferType FrameBufferBack;

ModeSketch ModeSketchInstance(&FrameBufferFront, &FrameBufferBack);
ModeGame ModeGameInstance(&FrameBufferFront, &FrameBufferBack);
ModeOption ModeOptionInstance(&FrameBufferFront, &FrameBufferBack);


static ModeController ModeControllerInstance;

ModeController* ModeController::getInstance()
{
    return &ModeControllerInstance;
}

ModeBase* ModeController::modeToPointer(ModeBase::Mode mode)
{
    switch (mode) {
    case ModeBase::Mode::Sketch:
        return &ModeSketchInstance;
    case ModeBase::Mode::Game:
        return &ModeGameInstance;
    case ModeBase::Mode::Option:
    default:
        return &ModeOptionInstance;
    }
}


ModeController::ModeController()
    : m_cursorSpeed(3),
      m_shouldEraseFrontBuffer(true),
      m_shouldEraseBackBuffer(true),
      m_currentMode(ModeBase::Mode::Sketch),
      m_previousMode(ModeBase::Mode::Sketch),
      m_nextMode(ModeBase::Mode::Option)
{
}

ModeBase* ModeController::updateMode()
{
    if (m_nextMode == ModeBase::Mode::None)
        return modeToPointer(m_currentMode);

    m_previousMode = m_currentMode;
    m_currentMode = m_nextMode;
    m_nextMode = ModeBase::Mode::None;

    ModeBase* modePtr = modeToPointer(m_currentMode);
    modePtr->enterMode();

    return modePtr;
}
