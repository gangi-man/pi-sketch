#include "mode_game.h"

#include "graphics/texture.h"
#include "mode_controller.h"
#include "mode_game_images.h"
#include "mode_game_data.h"
#include "mode_game_stage.h"
#include "pico/stdlib.h"

#include <math.h>
#include <stdio.h>


constexpr size_t StageCount = 5;
ModeGame::Stage* Stages[StageCount] = {
    &stage1,
    &stage2,
    &stage3,
    &stage4,
    &stage5
};

ModeGame::StageX* StageXes[StageCount] = {
    &stage_data_stage1,
    &stage_data_stage2,
    &stage_data_stage3,
    &stage_data_stage4,
    &stage_data_stage5,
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
        m_status = Failed;
    }

    if (color == 0xe0) {
        m_displayGood.setShow(true);
        m_displayFailed.setShow(false);
        m_status = Cleared;
    }
}

/*
void ModeGame::expandStage0()
{
    Stage* stage = Stages[m_stage];
    
    uint16_t x = 0;
    uint16_t y = 0;
    for (int i=0; i<stage->dataLength; i++) {
        uint8_t color = stage->compressedData[2*i];
        uint8_t length = stage->compressedData[2*i+1];

        for (int j=0; j<length; j++) {
            bgBuffer()->setPixel(x, y, color);
            if (++x>=Video::Width) {
                x=0;
                y++;
            }
        }
    }

    m_cursorX = stage->startX;
    m_cursorY = stage->startY;

    m_displayGood.setShow(false);
    m_displayFailed.setShow(false);

    bgBuffer()->setPixel(m_cursorX, m_cursorY, MyPositionColor);
}
*/

void ModeGame::expandStage()
{
    StageX* stage = StageXes[m_stage];

    bgBuffer()->clear(0x00);
    Texture::draw(bgBuffer(), stage->texture, 0, 0);
    
    m_cursorX = stage->startX;
    m_cursorY = stage->startY;

    m_displayGood.setShow(false);
    m_displayFailed.setShow(false);

    bgBuffer()->setPixel(m_cursorX, m_cursorY, MyPositionColor);
}

void ModeGame::enterMode() {
    fgBuffer()->clear();
}

ModeGame::ModeGame(FrameBufferType* fgBuffer, FrameBufferType* bgBuffer) :
    ModeBase(fgBuffer, bgBuffer),
    m_stage(0),
    m_status(None),
    m_displayGood(texture_game_good, fgBuffer, 95, 80),
    m_displayFailed(texture_game_failed, fgBuffer, 95, 120)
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
        gameCheck();
        bgBuffer()->setPixel(m_cursorX, m_cursorY, MyPositionColor);
    }
}


void ModeGame::update(int16_t dx, int16_t dy, bool enter, bool dismiss) {
    if (m_status == None) {
        m_stage = 0;
        expandStage();
        m_status = Playing;
    }

    if (m_status==Playing)
        updatePosition(dx, dy);

    if (enter) {
        if (m_status == Cleared)
            m_stage = (m_stage + 1) % StageCount;
        if (m_status == Cleared || m_status == Failed) {
            expandStage();
            m_status = Playing;
        }
    }

    m_displayGood.update();
    m_displayFailed.update();

    if (dismiss) {
        printf("DOGDOG...\r\n");
        ModeController::getInstance()->setNextMode(ModeBase::Mode::Option);

        /*
        bgBuffer()->clear((0x07 << 2) | 0x03);
        Texture::draw(bgBuffer(), stage_data_stage2.texture, 0, 0);
        */
    }
}
