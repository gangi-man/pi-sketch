#include "mode_option.h"
#include "pico/stdlib.h"
#include "draw_graphics.h"
#include "mode_controller.h"
#include <cstdint>
#include <cmath>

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

constexpr uint32_t DisplayElementCount = 9;

ModeOption::DisplayElement* DisplayElements[DisplayElementCount] =
{
    &MenuBase,
    &MenuGame,
    &MenuDraw,
    &MenuErase,
    &MenuNo1,
    &MenuNo2,
    &MenuNo3,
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

    for(uint32_t i=0; i<DisplayElementCount; i++)
        DisplayElements[i]->drawn = false;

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
        ModeController::getInstance()->setNextMode(ModeCommonData::Mode::Game);
        return ModeCommonData::Mode::Option;
    };
    MenuDraw.callback = [] {
        ModeController::getInstance()->setNextMode(ModeCommonData::Mode::Sketch);
        return ModeCommonData::Mode::Sketch;
    };
    MenuErase.callback = [this] {
        ModeController::getInstance()->setShouldEraseFrontBuffer(true);
        ModeController::getInstance()->setShouldEraseBackBuffer(true);
        ModeController::getInstance()->setNextMode(ModeController::getInstance()->previousMode());
        
        return ModeCommonData::Mode::Option;
    };
    MenuBase.callback = [] {
        printf("Basebasebase\r\n");
        return ModeCommonData::Mode::Option;
    };
    setSpeed(ModeController::getInstance()->cursorSpeed());
}

uint32_t ModeOption::findNearestDisplayElement()
{
    uint32_t found = 0;
    uint32_t distance = UINT32_MAX;
    for (uint32_t i=1; i<DisplayElementCount; i++)
    {
        DisplayElement &e = *DisplayElements[i];

        int32_t w = e.pixel_data->width;
        int32_t h = e.pixel_data->height;
        if ((e.x < m_cursorX) && (m_cursorX < e.x+w) &&
            (e.y < m_cursorY) && (m_cursorY < e.y+h))
            return i;
        
        int32_t cx = e.x + w/2;
        int32_t cy = e.y + h/2;
        uint32_t d = std::abs(cx - m_cursorX) + std::abs(cy - m_cursorY);
        if (d < distance) {
            distance = d;
            found = i;
        }
    }

    return found;
}

ModeCommonData::Mode ModeOption::updateOverlap(bool enterButton)
{
    uint32_t found = findNearestDisplayElement();
    for (uint32_t i=1; i<DisplayElementCount; i++) {
        DisplayElement& e = *DisplayElements[i];
        if (i==found) {
            e.blink = true;
            if (enterButton)
                e.callback();
        } else {
            if (e.blink)
                e.drawn = false;
            e.blink = false;
        }
    }
    
    return ModeCommonData::Mode::Option;
}

void ModeOption::setSpeed(uint8_t speed)
{
    const uint MenuNo1Index = 4;
    
    ModeController::getInstance()->setCursorSpeed(speed);
    for (uint i=MenuNo1Index; i<DisplayElementCount; i++) {
        DisplayElements[i]->drawn = false;
        DisplayElements[i]->inverse = false;
    }
    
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

    for (uint i=0; i<DisplayElementCount; i++)
        drawOptionImage(*DisplayElements[i], blinkUpdate, blinkState);
}


ModeCommonData::Mode ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
{
    const int16_t MenuMinX = 100 + 37;
    const int16_t MenuMaxX = 225 + 37;
    const int16_t MenuMinY = 6 + 70;
    const int16_t MenuMaxY = 93 + 70;

    m_cursorX += dx * 9;
    m_cursorY += dy * 9;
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
