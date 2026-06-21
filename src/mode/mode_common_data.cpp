#include "mode_common_data.h"

ModeCommonData ModeCommonDataInstance;

ModeCommonData* ModeCommonData::getInstance()
{
    return &ModeCommonDataInstance;
}
