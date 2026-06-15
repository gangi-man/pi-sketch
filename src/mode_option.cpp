#include "mode_option.h"
#include "video_configuration.h"
#include "draw_graphics.h"


const ModeOption::ImagePosition MenuBase = {
    .pixel_data = &PixelData_menu,
    .x = 37,
    .y = 70,
};

const ModeOption::ImagePosition MenuGame = {
    .pixel_data = &PixelData_menu_game,
    .x = 126,
    .y = 107,
};

const ModeOption::ImagePosition MenuDraw = {
    .pixel_data = &PixelData_menu_draw,
    .x = 200,
    .y = 107,
};

const ModeOption::ImagePosition MenuErase = {
    .pixel_data = &PixelData_menu_erase,
    .x = 47,
    .y = 140,
};

const ModeOption::ImagePosition MenuNo1 = {
    .pixel_data = &PixelData_menu_1,
    .x = 136,
    .y = 74,
};

const ModeOption::ImagePosition MenuNo2 = {
    .pixel_data = &PixelData_menu_2,
    .x = 162,
    .y = 74,
};

const ModeOption::ImagePosition MenuNo3 = {
    .pixel_data = &PixelData_menu_3,
    .x = 188,
    .y = 74,
};

const ModeOption::ImagePosition MenuNo4 = {
    .pixel_data = &PixelData_menu_4,
    .x = 214,
    .y = 74,
};

const ModeOption::ImagePosition MenuNo5 = {
    .pixel_data = &PixelData_menu_5,
    .x = 240,
    .y = 74,
};


void ModeOption::drawOptionImage(const ImagePosition imagePosition, bool inverse)
{
    DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                            imagePosition.pixel_data,
                                                            imagePosition.x,
                                                            imagePosition.y,
                                                            true,
                                                            inverse);
}

void ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    static uint8_t color = 0;
    if (enter) {
        color = color >> 3;
        if (color == 0)
            color = 0xe0;

        fgBuffer()->clear(0x00);
        for (int x=0; x<Video::Width/2; x++)
            for (int y=0; y<Video::Height/2; y++)
                fgBuffer()->setPixel(x, y, color);

        drawOptionImage(MenuBase);

        drawOptionImage(MenuNo1);
        drawOptionImage(MenuNo2);
        drawOptionImage(MenuNo3, true);
        drawOptionImage(MenuNo4);
        drawOptionImage(MenuNo5);

        drawOptionImage(MenuGame);
        drawOptionImage(MenuDraw, true);
        drawOptionImage(MenuErase);
    }
}
