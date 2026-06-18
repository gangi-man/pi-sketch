#include "mode_sketchpad.h"
#include "draw_graphics.h"

#include <stdio.h>


ModeBase::Mode ModeSketch::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    static bool test_bt = false;
    static int16_t xpos = 0;
    static int16_t ypos = 0;
    
    m_cursorX += dx;
    m_cursorY += dy;

    if (m_cursorX < 0)
        m_cursorX = 0;
    if (m_cursorX >= Video::Width)
        m_cursorX = Video::Width;

    if (bgBuffer())
        bgBuffer()->setPixel(m_cursorX, m_cursorY, 0xff);

    if (enter) {
        /*
        if (test_bt) {
            fgBuffer()->clear(0x00);
        } else {
            DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                                    &PixelData_testface1_png,
                                                                    xpos-50, ypos-50);
            xpos = xpos + 47;
            ypos = ypos + 43;
            xpos = xpos % (Video::Width+100);
            ypos = ypos % (Video::Height+100);
        }
        test_bt = !test_bt;
        */
    }

    if (dismiss) {
        printf("GO TO OPTION");
        return Mode::Option;
    }
    return Mode::Sketch;
}
