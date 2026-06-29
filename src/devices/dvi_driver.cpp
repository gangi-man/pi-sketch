#include "dvi_driver.h"

#include "project_configuration.h"
#include <string.h>

#define VREG_VSEL VREG_VOLTAGE_1_20
#define DVI_TIMING dvi_timing_640x480p_60hz


DviDriver DviDriverInstance;

DviDriver* DviDriver::getInstance()
{
    return &DviDriverInstance;
}


void DviDriver::core1_main()
{
    dvi_inst* dvi0 = DviDriver::getInstance()->getDvi();
    
    dvi_register_irqs_this_core(dvi0, DMA_IRQ_0);
    while (queue_is_empty(&dvi0->q_colour_valid))
        __wfe();

    dvi_start(dvi0);
    dvi_scanbuf_main_8bpp(dvi0);
}


static volatile int cb_counter = 0;
void scan_callback()
{
    cb_counter++;
}


void DviDriver::initialize()
{
    vreg_set_voltage(VREG_VSEL);
    sleep_ms(10);
    set_sys_clock_khz(DVI_TIMING.bit_clk_khz, true);

    setup_default_uart();

    memset(&m_dvi, 0, sizeof(m_dvi));

    m_dvi.timing = &DVI_TIMING;
    m_dvi.ser_cfg = DVI_DEFAULT_SERIAL_CONFIG;
    // m_dvi.scanline_callback = scan_callback;
    dvi_init(&m_dvi, next_striped_spin_lock_num(), next_striped_spin_lock_num());

    multicore_launch_core1(DviDriver::core1_main);
}

void DviDriver::updateScanlines(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer)
{
    static uint8_t line_buffer[Video::Width];
    uint8_t* scanline;
    
    for (uint y=0; y<Video::Height; y++) {
        bgBuffer->copyScanline(line_buffer, y);
        fgBuffer->copyScanline(line_buffer, y, true);
        
        scanline = line_buffer;
        queue_add_blocking_u32(&m_dvi.q_colour_valid, &scanline);
        queue_remove_blocking_u32(&m_dvi.q_colour_free, &scanline);
    }
}
