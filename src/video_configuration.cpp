#include "video_configuration.h"

GlobalState GlobalStateInstance;

GlobalState* GlobalState::getInstance()
{
    return &GlobalStateInstance;
}
