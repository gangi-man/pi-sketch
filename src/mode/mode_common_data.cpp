#include "mode_common_data.h"
#include "frame_buffer.h"


#if 0
FrameBufferType FrameBufferFront;
FrameBufferType FrameBufferBack;

ModeOption ModeOptionInstance(&FrameBufferFront, &FrameBufferBack);
ModeSketch ModeSketchInstance(&FrameBufferFront, &FrameBufferBack);
ModeGame ModeGameInstance(&FrameBufferFront, &FrameBufferBack);


ModeCommonData ModeCommonDataInstance;

ModeCommonData* ModeCommonData::getInstance()
{
    return &ModeCommonDataInstance;
}


ModeCommonData::ModeCommonData()
    : cursorSpeed(3),
      eraseDrawBuffer(false)
{
    FrameBufferFront.clear(0x00);
    FrameBufferBack.clear(0x03);
}

ModeBase* ModeCommonData::updateMode()
{
    return &ModeSketch;
}

#endif
