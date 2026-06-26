#include "mode_game.h"
#include "mode_game_data.h"
#include "mode_controller.h"
#include "graphics/texture.h"

#include "mode_game_images.h"

#include <stdio.h>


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

void ModeGame::check()
{
    uint8_t color = bgBuffer()->getPixel(m_cursorX, m_cursorY);

    if (color == 0x01c) {
        printf("OUCH!\r\n");
    }

    if (color == 0xe0) {
        printf("GOAL!!!!!!!!!!!!!!!!!!!!\r\n");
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
    m_displayGood(game_good, fgBuffer, 100, 100),
    m_displayFailed(game_failed, fgBuffer, 100, 150)
{
}


void ModeGame::update(int16_t dx, int16_t dy, bool enter, bool dismiss) {
    const uint8_t myColor = 0xfc;
    static bool done = false;
    if (!done) {
        printf("EXPAND!!!!!\r\n");
        expandStage(stage1);
        expandStage(stage2);
        expandStage(stage3);
        expandStage(stage4);
        expandStage(stage5);        
        
        done = true;
        bgBuffer()->setPixel(m_cursorX, m_cursorY, myColor);
    }

    m_cursorX += dx;
    m_cursorY += dy;
    normalizePosition();

    if ((dx != 0) || (dy != 0)) {
        check();
        
        bgBuffer()->setPixel(m_cursorX, m_cursorY, myColor);
    }

    static int myx = 0;
    static int myy = 0;
    if (enter) {
        /*
        Texture::draw(fgBuffer(), game_failed, myx % Video::Width, myy%Video::Height, false);
        myx+=59;
        myy+=113;
        */
        m_displayGood.update();
        m_displayFailed.update();
    }

    if (dismiss)
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Option);
}
