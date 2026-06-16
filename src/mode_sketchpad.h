#pragma once
#include "mode_base.h"


class ModeSketch : public ModeBase {
    
public:
    Mode mode() override { return Mode::Sketch; }
    
    void enterMode() override { }
    void exitMode() override { }
    Mode update(int16_t dx, int16_t dy, bool enter, bool dismiss) override;
};
