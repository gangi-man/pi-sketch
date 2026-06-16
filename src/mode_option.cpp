#include "mode_option.h"
#include "pico/stdlib.h"
#include "video_configuration.h"
#include "draw_graphics.h"


ModeOption::ImagePosition MenuBase = {
    .pixel_data = &PixelData_menu,
    .x = 37,
    .y = 70,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuGame = {
    .pixel_data = &PixelData_menu_game,
    .x = 126,
    .y = 107,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuDraw = {
    .pixel_data = &PixelData_menu_draw,
    .x = 200,
    .y = 107,
    .inverse = true,
    .blink = true,
};

ModeOption::ImagePosition MenuErase = {
    .pixel_data = &PixelData_menu_erase,
    .x = 47,
    .y = 140,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuNo1 = {
    .pixel_data = &PixelData_menu_1,
    .x = 136,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuNo2 = {
    .pixel_data = &PixelData_menu_2,
    .x = 162,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuNo3 = {
    .pixel_data = &PixelData_menu_3,
    .x = 188,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuNo4 = {
    .pixel_data = &PixelData_menu_4,
    .x = 214,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::ImagePosition MenuNo5 = {
    .pixel_data = &PixelData_menu_5,
    .x = 240,
    .y = 74,
    .inverse = true,
    .blink = true,
};


void ModeOption::drawOptionImage(ImagePosition& imagePosition, bool blinkUpdate, bool blinkState)
{
    if (blinkUpdate && imagePosition.blink) {
        if (blinkState)
            DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                                    imagePosition.pixel_data,
                                                                    imagePosition.x,
                                                                    imagePosition.y,
                                                                    true,
                                                                    imagePosition.inverse);
        else
            DrawGraphics<Video::Width, Video::Height>::erasePixelData(fgBuffer(),
                                                                      imagePosition.pixel_data,
                                                                      imagePosition.x,
                                                                      imagePosition.y,
                                                                      0xff);
        imagePosition.drawn = true;
        return;
    }
    
    if (imagePosition.drawn)
        return;

    DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                            imagePosition.pixel_data,
                                                            imagePosition.x,
                                                            imagePosition.y,
                                                            true,
                                                            imagePosition.inverse);
    imagePosition.drawn = true;
}

void ModeOption::enterMode()
{
    fgBuffer()->clear(0x00);
    
    MenuBase.drawn = false;

    MenuNo1.drawn = false;
    MenuNo2.drawn = false;
    MenuNo3.drawn = false;
    MenuNo4.drawn = false;
    MenuNo5.drawn = false;

    MenuGame.drawn = false;
    MenuDraw.drawn = false;
    MenuErase.drawn = false;

    m_blinkTime = time_us_64();
}

void ModeOption::updateScreen()
{
    static bool blinkState = true;

    bool blinkUpdate = false;
    uint64_t currentTime = time_us_64();
    if ((currentTime - m_blinkTime) > BlinkIntervalUS) {
        m_blinkTime = currentTime;
        blinkUpdate = true;
        blinkState = !blinkState;
    }

    drawOptionImage(MenuBase, blinkUpdate, blinkState);

    drawOptionImage(MenuNo1, blinkUpdate, blinkState);
    drawOptionImage(MenuNo2, blinkUpdate, blinkState);
    drawOptionImage(MenuNo3, blinkUpdate, blinkState);
    drawOptionImage(MenuNo4, blinkUpdate, blinkState);
    drawOptionImage(MenuNo5, blinkUpdate, blinkState);

    drawOptionImage(MenuGame, blinkUpdate, blinkState);
    drawOptionImage(MenuDraw, blinkUpdate, blinkState);

    drawOptionImage(MenuErase, blinkUpdate, blinkState);
}


void ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    updateScreen();
}
