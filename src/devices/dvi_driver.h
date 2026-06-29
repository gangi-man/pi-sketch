#pragma once

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "hardware/clocks.h"
#include "hardware/irq.h"
#include "hardware/sync.h"
#include "hardware/gpio.h"
#include "hardware/vreg.h"


#include "dvi.h"
#include "dvi_serialiser.h"
#include "common_dvi_pin_configs.h"
#include "graphics/frame_buffer.h"


class DviDriver {
    static void core1_main();

    struct dvi_inst m_dvi;
    
public:
    static DviDriver* getInstance();
    
    void initialize();
    dvi_inst* getDvi() { return &m_dvi; }
    void updateScanlines(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer);
};
