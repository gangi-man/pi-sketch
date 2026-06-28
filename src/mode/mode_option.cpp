#include "mode_option.h"

//#include "draw_graphics.h"
#include "mode_controller.h"

#include "graphics/texture.h"
#include "graphics/display_element.h"
#include "mode_option_images2.h"

#include "pico/stdlib.h"
#include <cstdint>
#include <cmath>
#include <stdio.h>


DisplayElement DisplayElementList[] = {
    DisplayElement(texture_menu_base, 37, 70),
    DisplayElement(texture_menu_game, 126, 107),
    DisplayElement(texture_menu_draw, 200, 107),
    DisplayElement(texture_menu_erase, 47, 140),
    DisplayElement(texture_menu_no_1, 136, 74),
    DisplayElement(texture_menu_no_2, 162, 74),    
    DisplayElement(texture_menu_no_3, 188, 74),    
    DisplayElement(texture_menu_no_4, 214, 74),    
    DisplayElement(texture_menu_no_5, 240, 74),    
};

const size_t DisplayElementListSize = sizeof(DisplayElementList)/sizeof(DisplayElement);

DisplayElement &MenuGameX = DisplayElementList[1];
DisplayElement &MenuDrawX = DisplayElementList[2];
DisplayElement &MenuEraseX = DisplayElementList[3];
DisplayElement &MenuNo1_ = DisplayElementList[4];
DisplayElement &MenuNo2_ = DisplayElementList[5];
DisplayElement &MenuNo3_ = DisplayElementList[6];
DisplayElement &MenuNo4_ = DisplayElementList[7];
DisplayElement &MenuNo5_ = DisplayElementList[8];

#if 0
ModeOption::DisplayElementX MenuBase = {
    .pixel_data = &PixelData_menu,
    .x = 37,
    .y = 70,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuGame = {
    .pixel_data = &PixelData_menu_game,
    .x = 126,
    .y = 107,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuDraw = {
    .pixel_data = &PixelData_menu_draw,
    .x = 200,
    .y = 107,
    .inverse = true,
    .blink = false,
};

ModeOption::DisplayElementX MenuErase = {
    .pixel_data = &PixelData_menu_erase,
    .x = 47,
    .y = 140,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuNo1 = {
    .pixel_data = &PixelData_menu_1,
    .x = 136,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuNo2 = {
    .pixel_data = &PixelData_menu_2,
    .x = 162,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuNo3 = {
    .pixel_data = &PixelData_menu_3,
    .x = 188,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuNo4 = {
    .pixel_data = &PixelData_menu_4,
    .x = 214,
    .y = 74,
    .inverse = false,
    .blink = false,
};

ModeOption::DisplayElementX MenuNo5 = {
    .pixel_data = &PixelData_menu_5,
    .x = 240,
    .y = 74,
    .inverse = true,
    .blink = false,
};

constexpr uint32_t DisplayElementXCount = 9;


ModeOption::DisplayElementX* DisplayElementXs[DisplayElementXCount] =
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
#endif


ModeOption::ModeOption(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
    ModeBase(fgBuffer, bgBuffer),
    m_displayMode(ModeBase::Mode::Sketch)
{
    printf("** SIZE:%d **\r\n\r\n", DisplayElementListSize);
    for (int i=0; i<DisplayElementListSize; i++) {
        DisplayElementList[i].setBuffer(fgBuffer);
    }
}

void ModeOption::drawOptionImage(DisplayElementX& displayElement, bool blinkUpdate, bool blinkState)
{
#if 0
    if (blinkUpdate && displayElement.blink) {
        if (blinkState)
            DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                                    displayElement.pixel_data,
                                                                    displayElement.x,
                                                                    displayElement.y,
                                                                    true,
                                                                    displayElement.inverse);
        else
            DrawGraphics<Video::Width, Video::Height>::erasePixelData(fgBuffer(),
                                                                      displayElement.pixel_data,
                                                                      displayElement.x,
                                                                      displayElement.y,
                                                                      0xff);
        displayElement.drawn = true;
        return;
    }
    
    if (displayElement.drawn)
        return;

    DrawGraphics<Video::Width, Video::Height>::putPixelData(fgBuffer(),
                                                            displayElement.pixel_data,
                                                            displayElement.x,
                                                            displayElement.y,
                                                            true,
                                                            displayElement.inverse);
    displayElement.drawn = true;
#endif
}

void ModeOption::enterMode()
{
    fgBuffer()->clear(0x00);

#if 0
    for(uint32_t i=0; i<DisplayElementXCount; i++)
        DisplayElementXs[i]->drawn = false;

    m_blinkTime = time_us_64();

    m_cursorX = Video::Width / 2;
    m_cursorY = Video::Height / 2;

    MenuNo1.callback = [this] { setSpeed(1); };
    MenuNo2.callback = [this] { setSpeed(2); };
    MenuNo3.callback = [this] { setSpeed(3); };
    MenuNo4.callback = [this] { setSpeed(4); };
    MenuNo5.callback = [this] { setSpeed(5); };

    MenuGame.callback = [] {
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Game);
    };
    MenuDraw.callback = [] {
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Sketch);
    };
    MenuErase.callback = [this] {
        ModeController::getInstance()->setShouldEraseFrontBuffer(true);
        ModeController::getInstance()->setShouldEraseBackBuffer(true);
        ModeController::getInstance()->setNextMode(ModeController::getInstance()->previousMode());
    };
    MenuBase.callback = [] {
    };
    setSpeed(ModeController::getInstance()->cursorSpeed());
#endif
    MenuGameX.setCallback([] {
        printf("GAME CB!!!!\r\n");
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Game);
    });
    
    MenuDrawX.setCallback([] {
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Sketch);
    });
    MenuEraseX.setCallback([] {
        ModeController::getInstance()->setShouldEraseFrontBuffer(true);
        ModeController::getInstance()->setShouldEraseBackBuffer(true);
        ModeController::getInstance()->setNextMode(ModeController::getInstance()->previousMode());
    });

    MenuNo1_.setCallback([this] { setSpeed(1); });
    MenuNo2_.setCallback([this] { setSpeed(2); });
    MenuNo3_.setCallback([this] { setSpeed(3); });
    MenuNo4_.setCallback([this] { setSpeed(4); });
    MenuNo5_.setCallback([this] { setSpeed(5); });

    for (int i=0; i<DisplayElementListSize; i++)
        DisplayElementList[i].setDirty();
}

uint32_t ModeOption::findNearestDisplayElementX()
{
#if 0
    uint32_t found = 0;
    uint32_t distance = UINT32_MAX;
    for (uint32_t i=1; i<DisplayElementXCount; i++)
    {
        DisplayElementX &e = *DisplayElementXs[i];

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
#endif
    return 0;
}

void ModeOption::updateOverlap(bool enterButton)
{
#if 0
    uint32_t found = findNearestDisplayElementX();
    for (uint32_t i=1; i<DisplayElementXCount; i++) {
        DisplayElementX& e = *DisplayElementXs[i];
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
#endif
    int nearestIndex;
    int32_t distance = INT32_MAX;
    for (int i=1; i<DisplayElementListSize; i++) {
        int32_t d = DisplayElementList[i].distance(m_cursorX, m_cursorY);
        if (d < distance) {
            distance = d;
            nearestIndex = i;
        }
    }

    for (int i=1; i<DisplayElementListSize; i++) {
        if (DisplayElementList[i].isOverlap(m_cursorX, m_cursorY))
            nearestIndex = i;
    }

    for (int i=1; i<DisplayElementListSize; i++) {
        if (i==nearestIndex) {
            DisplayElementList[i].setBlink(true);
            if (enterButton) {
                printf("!CALLBAKCK %d\r\n", i);
                DisplayElementList[i].invokeCallback();
            }
        } else
            DisplayElementList[i].setBlink(false);
    }
}

void ModeOption::setSpeed(uint8_t speed)
{
    const uint MenuNo1Index = 4;

    ModeController::getInstance()->setCursorSpeed(speed);

#if 0
    for (uint i=MenuNo1Index; i<DisplayElementXCount; i++) {
        //DisplayElementXs[i]->drawn = false;
        //DisplayElementXs[i]->inverse = false;
        DisplayElementList[i]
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
#endif
}

void ModeOption::updateScreen()
{
#if 0
    static bool blinkState = true;

    bool blinkUpdate = false;
    uint64_t currentTime = time_us_64();
    if ((currentTime - m_blinkTime) > BlinkIntervalUS) {
        m_blinkTime = currentTime;
        blinkUpdate = true;
        blinkState = !blinkState;
    }

    for (uint i=0; i<DisplayElementXCount; i++)
        drawOptionImage(*DisplayElementXs[i], blinkUpdate, blinkState);
#endif
    for (int i=0; i<DisplayElementListSize; i++) {
        DisplayElementList[i].update();
    }
}


void ModeOption::update(int16_t dx, int16_t dy, bool enter, bool dismiss)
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

    updateOverlap(enter);
    updateScreen();
}
