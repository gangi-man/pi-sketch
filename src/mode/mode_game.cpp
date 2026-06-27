#include "mode_game.h"

#include "graphics/texture.h"
#include "mode_controller.h"
#include "mode_game_images.h"
#include "mode_game_data.h"
#include "pico/stdlib.h"

#include <math.h>
#include <stdio.h>

ModeGame::Stage* Stages[] = {
    &stage1,
    &stage2,
    &stage3,
    &stage4,
    &stage5
};


void ModeGame::normalizePosition()
{
    if (m_cursorX<0)
        m_cursorX = 0;
    if (m_cursorX>=Video::Width)
        m_cursorX = Video::Width-1;

    if (m_cursorY<0)
        m_cursorY = 0;
    if (m_cursorY>=Video::Height)
        m_cursorY = Video::Height-1;
}

void ModeGame::gameCheck()
{
    uint8_t color = bgBuffer()->getPixel(m_cursorX, m_cursorY);

    if (color == 0x01c) {
        printf("OUCH!\r\n");
        m_displayGood.setShow(false);
        m_displayFailed.setShow(true);
    }

    if (color == 0xe0) {
        m_displayGood.setShow(true);
        m_displayFailed.setShow(false);
    }
}

void ModeGame::expandStage(const ModeGame::Stage& stage)
{
    uint16_t x = 0;
    uint16_t y = 0;
    for (int i=0; i<stage.dataLength; i++) {
        uint8_t color = stage.compressedData[2*i];
        uint8_t length = stage.compressedData[2*i+1];

        for (int j=0; j<length; j++) {
            bgBuffer()->setPixel(x, y, color);
            if (++x>=Video::Width) {
                x=0;
                y++;
            }
        }
    }

    m_cursorX = stage.startX;
    m_cursorY = stage.startY;
}

void ModeGame::enterMode() {
    fgBuffer()->clear();
}

ModeGame::ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
    ModeBase(fgBuffer, bgBuffer),
    m_stage(0),
    m_status(None),
    m_displayGood(game_good, fgBuffer, 95, 80),
    m_displayFailed(game_failed, fgBuffer, 95, 120)
{
    m_displayGood.setShow(false);
    m_displayFailed.setShow(false);
}

void ModeGame::updatePosition(int16_t dx, int16_t dy)
{
    m_cursorX += dx;
    m_cursorY += dy;
    normalizePosition();

    if ((dx != 0) || (dy != 0)) {
        bgBuffer()->setPixel(m_cursorX, m_cursorY, MyPositionColor);
        gameCheck();
    }
}


void ModeGame::update(int16_t dx, int16_t dy, bool enter, bool dismiss) {
    if (m_status == None) {
        expandStage(*Stages[m_stage]);
        bgBuffer()->setPixel(m_cursorX, m_cursorY, MyPositionColor);
        m_status = Playing;
    }

    updatePosition(dx, dy);


    if (enter) {
        static bool good = false;
        good = !good;

        m_displayGood.setShow(good);
        m_displayFailed.setShow(!good);
        
        if (good) {
            m_displayFailed.update();
            m_displayGood.update();
        } else {
            m_displayFailed.update();
            m_displayGood.update();
        }
    }

    m_displayGood.update();
    m_displayFailed.update();

    if (dismiss)
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Option);
}
