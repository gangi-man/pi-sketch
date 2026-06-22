#include "mode_option.h"
#include "pico/stdlib.h"
#include "draw_graphics.h"
#include "mode_controller.h"

#include <stdio.h>


ModeOption::DisplayElement MenuBase = {
    .pixel_data = &PixelData_menu,
    .x = 37,
    .y = 70,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuGame = {
    .pixel_data = &PixelData_menu_game,
    .x = 126,
    .y = 107,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuDraw = {
    .pixel_data = &PixelData_menu_draw,
    .x = 200,
    .y = 107,
    .inverse = true,
    .blink = false,
};

ModeOption::DisplayElement MenuErase = {
    .pixel_data = &PixelData_menu_erase,
    .x = 47,
    .y = 140,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuNo1 = {
    .pixel_data = &PixelData_menu_1,
    .x = 136,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuNo2 = {
    .pixel_data = &PixelData_menu_2,
    .x = 162,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuNo3 = {
    .pixel_data = &PixelData_menu_3,
    .x = 188,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuNo4 = {
    .pixel_data = &PixelData_menu_4,
    .x = 214,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElement MenuNo5 = {
    .pixel_data = &PixelData_menu_5,
    .x = 240,
    .y = 74,
    .inverse = true,
    .blink = false,
};

ModeOption::DisplayElement* DisplayElements[] =
{
    &MenuNo4,
    &MenuNo5
};



void ModeOption::drawOptionImage(DisplayElement& imagePosition, bool blinkUpdate, bool blinkState)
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

    m_cursorX = Video::Width / 2;
    m_cursorY = Video::Height / 2;

    MenuNo1.callback = [this] { setSpeed(1); return ModeCommonData::Mode::Option; };
    MenuNo2.callback = [this] { setSpeed(2); return ModeCommonData::Mode::Option; };
    MenuNo3.callback = [this] { setSpeed(3); return ModeCommonData::Mode::Option; };
    MenuNo4.callback = [this] { setSpeed(4); return ModeCommonData::Mode::Option; };
    MenuNo5.callback = [this] { setSpeed(5); return ModeCommonData::Mode::Option; };

    MenuGame.callback = [] {
        printf("HELLO GAME CALLBACK\r\n");
        return ModeCommonData::Mode::Option;
    };
    MenuDraw.callback = [] {
        printf("HELLO Draw CALLBACK\r\n");
        return ModeCommonData::Mode::Option;
    };
    MenuDraw.callback = [] {
        printf("HELLO Draw CALLBACK\r\n");
        return ModeCommonData::Mode::Sketch;
    };
    MenuErase.callback = [this] {
        printf("Erase\r\n");
        //bgBuffer()->clear(0x1a);
        //ModeCommonData::getInstance()->eraseDrawBuffer = true;
        ModeController::getInstance()->setShouldEraseBackBuffer(true);
        return ModeCommonData::Mode::Option;
    };
    MenuBase.callback = [] {
        printf("Basebasebase\r\n");
        return ModeCommonData::Mode::Option;
    };
    //setSpeed(ModeCommonData::getInstance()->cursorSpeed);
    setSpeed(ModeController::getInstance()->cursorSpeed());
}

bool ModeOption::checkOverlap(DisplayElement& imagePosition, uint16_t x, uint16_t y, bool enterButton)
{
    if ((imagePosition.x < x) && (x < imagePosition.x + imagePosition.pixel_data->width) &&
        (imagePosition.y < y) && (y < imagePosition.y + imagePosition.pixel_data->height)) {
        imagePosition.blink = true;

        return true;
        /*
        if (enterButton)
            imagePosition.callback();
        */
    } else {
        if (imagePosition.blink) {
            imagePosition.drawn = false;
            imagePosition.blink = false;
        }
    }
    return false;
}

ModeCommonData::Mode ModeOption::updateOverlap(bool enterButton)
{
    if (checkOverlap(MenuNo1, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuNo1.callback();
    if (checkOverlap(MenuNo2, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuNo2.callback();
    if (checkOverlap(MenuNo3, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuNo3.callback();
    if (checkOverlap(MenuNo4, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuNo4.callback();
    if (checkOverlap(MenuNo5, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuNo5.callback();

    if (checkOverlap(MenuGame, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuGame.callback();
    if (checkOverlap(MenuDraw, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuDraw.callback();
    if (checkOverlap(MenuErase, m_cursorX, m_cursorY, enterButton) && enterButton)
        return MenuErase.callback();

    return ModeCommonData::Mode::Option;
}

void ModeOption::setSpeed(uint8_t speed)
{
    MenuNo1.inverse = MenuNo2.inverse = MenuNo3.inverse = MenuNo4.inverse = MenuNo5.inverse = false;
    MenuNo1.drawn = MenuNo2.drawn= MenuNo3.drawn = MenuNo4.drawn = MenuNo5.drawn = false;
    //ModeCommonData::getInstance()->cursorSpeed = speed;
    ModeController::getInstance()->setCursorSpeed(speed);
    
    switch (speed) {
    case 1:
        MenuNo1.inverse = true;
        break;
    case 2:
        MenuNo2.inverse = true;
        break;
    case 3:
        MenuNo3.inverse = true;
        break;
    case 4:
        MenuNo4.inverse = true;
        break;
    case 5:
        MenuNo5.inverse = true;
        break;
    }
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


ModeCommonData::Mode ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    const int16_t MenuMinX = 100 + 37;
    const int16_t MenuMaxX = 225 + 37;
    const int16_t MenuMinY = 6 + 70;
    const int16_t MenuMaxY = 93 + 70;

    m_cursorX += dx * 26;
    m_cursorY += dy * 26;
    if (m_cursorX < MenuMinX)
        m_cursorX = MenuMinX;
    if (m_cursorX >= MenuMaxX)
        m_cursorX = MenuMaxX;
    
    if (m_cursorY < MenuMinY)
        m_cursorY = MenuMinY;
    if (m_cursorY >= MenuMaxY)
        m_cursorY = MenuMaxY;

    ModeCommonData::Mode nextMode = updateOverlap(enter);
    updateScreen();

    return nextMode;
}
