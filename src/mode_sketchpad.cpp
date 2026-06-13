#include "mode_sketchpad.h"
#include "draw_graphics.h"


void ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    static bool test_bt = false;
    
    m_cursorX += dx;
    m_cursorY += dy;

    if (m_cursorX < 0)
        m_cursorX = 0;
    if (m_cursorX >= Video::Width)
        m_cursorX = Video::Width;

    if (bgBuffer())
        bgBuffer()->setPixel(m_cursorX, m_cursorY, 0xff);

    if (enter) {
        if (test_bt) {
            fgBuffer()->clear(0x00);
            for (int y=100; y<150; y++)
                for (int x=100; x<150; x++)
                    fgBuffer()->setPixel(x, y, 252);

            for (int z=0; z<Video::Height; z++)
                fgBuffer()->setPixel(z, z, 0x01);
            
        } else {
            DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                                    &PixelData_testface1_png,
                                                                    100, 10);
        }
        test_bt = !test_bt;
    }
        
}
