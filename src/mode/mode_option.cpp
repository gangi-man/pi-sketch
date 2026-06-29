#include "mode_option.h"

#include "mode_controller.h"
#include "graphics/texture.h"
#include "graphics/display_element.h"
#include "mode_option_images.h"
#include "pico/stdlib.h"
#include <cstdint>
#include <cmath>
#include <stdio.h>


DisplayElement DisplayElementList[] = {
    DisplayElement(texture_menu_base, 37, 70),
    DisplayElement(texture_menu_game, 126, 107, 0xff),
    DisplayElement(texture_menu_draw, 200, 107, 0xff),
    DisplayElement(texture_menu_erase, 47, 140, 0xff),
    DisplayElement(texture_menu_no_1, 136, 74, 0xff),
    DisplayElement(texture_menu_no_2, 162, 74, 0xff),
    DisplayElement(texture_menu_no_3, 188, 74, 0xff),
    DisplayElement(texture_menu_no_4, 214, 74, 0xff),
    DisplayElement(texture_menu_no_5, 240, 74, 0xff),
};

const int DisplayElementListSize = sizeof(DisplayElementList)/sizeof(DisplayElement);

DisplayElement &MenuGameX = DisplayElementList[1];
DisplayElement &MenuDrawX = DisplayElementList[2];
DisplayElement &MenuEraseX = DisplayElementList[3];
DisplayElement &MenuNo1_ = DisplayElementList[4];
DisplayElement &MenuNo2_ = DisplayElementList[5];
DisplayElement &MenuNo3_ = DisplayElementList[6];
DisplayElement &MenuNo4_ = DisplayElementList[7];
DisplayElement &MenuNo5_ = DisplayElementList[8];


ModeOption::ModeOption(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
    ModeBase(fgBuffer, bgBuffer),
    m_displayMode(ModeBase::Mode::Sketch)
{
    for (int i=0; i<DisplayElementListSize; i++) {
        DisplayElementList[i].setBuffer(fgBuffer);
    }
}

void ModeOption::enterMode()
{
    fgBuffer()->clear(0x00);

    MenuGameX.setCallback([] {
        if (ModeController::getInstance()->previousMode() != Mode::Game)
            ModeController::getInstance()->setShouldReset(true);
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Game);
    });
    
    MenuDrawX.setCallback([] {
        if (ModeController::getInstance()->previousMode() != Mode::Sketch)
            ModeController::getInstance()->setShouldReset(true);
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Sketch);
    });
    MenuEraseX.setCallback([] {
        ModeController::getInstance()->setShouldReset(true);
        ModeController::getInstance()->setNextMode(ModeController::getInstance()->previousMode());
    });

    MenuNo1_.setCallback([this] { setSpeed(1); });
    MenuNo2_.setCallback([this] { setSpeed(2); });
    MenuNo3_.setCallback([this] { setSpeed(3); });
    MenuNo4_.setCallback([this] { setSpeed(4); });
    MenuNo5_.setCallback([this] { setSpeed(5); });

    setSpeed(ModeController::getInstance()->cursorSpeed());

    for (int i=0; i<DisplayElementListSize; i++)
        DisplayElementList[i].setDirty();
}


void ModeOption::updateOverlap(bool enterButton)
{
    int nearestIndex = 1;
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
                DisplayElementList[i].invokeCallback();
            }
        } else
            DisplayElementList[i].setBlink(false);
    }
}

void ModeOption::setSpeed(uint8_t speed)
{
    ModeController::getInstance()->setCursorSpeed(speed);

    for (int index=4; index<DisplayElementListSize; index++) {
        if (speed == (index-3))
            DisplayElementList[index].setInverse(true);
        else
            DisplayElementList[index].setInverse(false);
    }
}

void ModeOption::updateScreen()
{
    for (int i=0; i<DisplayElementListSize; i++)
        DisplayElementList[i].update();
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

    if (dismiss)
        ModeController::getInstance()->setNextMode(ModeController::getInstance()->previousMode());
}
