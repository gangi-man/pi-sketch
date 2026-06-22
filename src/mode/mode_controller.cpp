#include "mode_controller.h"
#include "frame_buffer.h"
#include "mode_option.h"
#include "mode_sketchpad.h"
#include "mode_game.h"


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

ModeBase* ModeController::modeToPointer(ModeCommonData::Mode mode)
{
    switch (mode) {
    case ModeCommonData::Sketch:
        return &ModeSketchInstance;
    case ModeCommonData::Game:
        return &ModeGameInstance;
    case ModeCommonData::Option:
    default:
        return &ModeOptionInstance;
    }
}


ModeController::ModeController()
    : m_cursorSpeed(3),
      m_shouldEraseFrontBuffer(true),
      m_shouldEraseBackBuffer(true),
      m_currentMode(ModeCommonData::Mode::Sketch),
      m_previousMode(ModeCommonData::Mode::Sketch),
      m_nextMode(ModeCommonData::Mode::Option)
{
}

ModeBase* ModeController::updateMode()
{
    if (m_nextMode == ModeCommonData::Mode::None)
        return modeToPointer(m_currentMode);

    m_previousMode = m_currentMode;
    m_currentMode = m_nextMode;
    m_nextMode = ModeCommonData::Mode::None;

    ModeBase* modePtr = modeToPointer(m_currentMode);
    modePtr->enterMode();

    return modePtr;
}
