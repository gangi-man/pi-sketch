#pragma once
#include "mode_base.h"


class ModeSketch : public ModeBase {
    
public:
    void enterMode() override { }
    void exitMode() override { }
    void update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
