#include "mode_controller.h"
#include "frame_buffer.h"
#include "mode_option.h"
#include "mode_sketchpad.h"
#include "mode_game.h"


FrameBufferType FrameBufferFront;
FrameBufferType FrameBufferBack;

ModeOption ModeOptionInstance(&FrameBufferFront, &FrameBufferBack);
ModeSketch ModeSketchInstance(&FrameBufferFront, &FrameBufferBack);
ModeGame ModeGameInstance(&FrameBufferFront, &FrameBufferBack);


static ModeController ModeControllerInstance;

ModeController* ModeController::getInstance()
{
    return &ModeControllerInstance;
}


ModeController::ModeController()
    : m_cursorSpeed(3),
      m_shouldEraseFrontBuffer(false),
      m_shouldEraseBackBuffer(false),
      m_currentMode(ModeCommonData::Mode::Sketch),
      m_previousMode(ModeCommonData::Mode::Sketch),
      m_nextMode(ModeCommonData::Mode::None)
{
}
