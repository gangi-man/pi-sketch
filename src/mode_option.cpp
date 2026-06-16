#include "mode_option.h"
#include "pico/stdlib.h"
#include "video_configuration.h"
#include "draw_graphics.h"


ModeOption::ImagePosition MenuBase = {
    .pixel_data = &PixelData_menu,
    .x = 37,
    .y = 70,
    .blink = false,
};

ModeOption::ImagePosition MenuGame = {
    .pixel_data = &PixelData_menu_game,
    .x = 126,
    .y = 107,
    .blink = false,
};

ModeOption::ImagePosition MenuDraw = {
    .pixel_data = &PixelData_menu_draw,
    .x = 200,
    .y = 107,
    .blink = true,
};

ModeOption::ImagePosition MenuErase = {
    .pixel_data = &PixelData_menu_erase,
    .x = 47,
    .y = 140,
    .blink = false,
};

ModeOption::ImagePosition MenuNo1 = {
    .pixel_data = &PixelData_menu_1,
    .x = 136,
    .y = 74,
    .blink = false,
};

ModeOption::ImagePosition MenuNo2 = {
    .pixel_data = &PixelData_menu_2,
    .x = 162,
    .y = 74,
    .blink = false,
};

ModeOption::ImagePosition MenuNo3 = {
    .pixel_data = &PixelData_menu_3,
    .x = 188,
    .y = 74,
    .blink = false,
};

ModeOption::ImagePosition MenuNo4 = {
    .pixel_data = &PixelData_menu_4,
    .x = 214,
    .y = 74,
    .blink = false,
};

ModeOption::ImagePosition MenuNo5 = {
    .pixel_data = &PixelData_menu_5,
    .x = 240,
    .y = 74,
    .blink = true,
};


void ModeOption::drawOptionImage(const ImagePosition imagePosition, bool inverse)
{
    static bool blinkState = true;
    
    uint64_t currentTime = time_us_64();
    if ((currentTime - m_blinkTime) > BlinkIntervalUS) {
    //if ((currentTime - m_blinkTime) > 1000) {    
        m_blinkTime = currentTime;
        blinkState = !blinkState;
    }

    //if (!imagePosition.blink || (imagePosition.blink && blinkState))
    if (blinkState)
        DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                                imagePosition.pixel_data,
                                                                imagePosition.x,
                                                                imagePosition.y,
                                                                true,
                                                                inverse);
    else
        DrawGraphics<Video::Width, Video::Height>::erasePixelData(fgBuffer(),
                                                                  imagePosition.pixel_data,
                                                                  imagePosition.x,
                                                                  imagePosition.y);
}

void ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    static uint8_t color = 0;
    if (true) {
        /*
        color = color >> 3;
        if (color == 0)
            color = 0xe0;


        fgBuffer()->clear(0x00);
        for (int x=0; x<Video::Width/2; x++)
            for (int y=0; y<Video::Height/2; y++)
                fgBuffer()->setPixel(x, y, color);
        */

#if 0
        drawOptionImage(MenuBase);

        drawOptionImage(MenuNo1);
        drawOptionImage(MenuNo2);
        drawOptionImage(MenuNo3, true);
        drawOptionImage(MenuNo4);
        drawOptionImage(MenuNo5);
#endif
        drawOptionImage(MenuGame);
        drawOptionImage(MenuDraw, true);
        drawOptionImage(MenuErase);
    }
}
