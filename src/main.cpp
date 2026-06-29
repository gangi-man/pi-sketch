#include <stdio.h>
#include "devices/button.h"
#include "devices/dvi_driver.h"
#include "devices/rotary_encoder.h"
#include "mode/mode_controller.h"


constexpr int ButtonDismissPort = 20;
constexpr int ButtonEnterPort = 26;
constexpr int RotarySwitchLeftPortA = 21;
constexpr int RotarySwitchLeftPortB = 22;
constexpr int RotarySwitchRightPortA = 27;
constexpr int RotarySwitchRightPortB = 28;

Button ButtonDismiss(ButtonDismissPort);
Button ButtonEnter(ButtonEnterPort);
RotaryEncoder RotarySwitchLeft(0, RotarySwitchLeftPortA, RotarySwitchLeftPortB);
RotaryEncoder RotarySwitchRight(1, RotarySwitchRightPortA, RotarySwitchRightPortB);


void initialize_devices()
{
    DviDriver::getInstance()->initialize();
    
    RotarySwitchLeft.initialize();
    RotarySwitchRight.initialize();

    ButtonDismiss.initialize();
    ButtonEnter.initialize();
}

int main() {
    stdio_init_all();
    initialize_devices();

    while(true) {
        ModeBase* currentModePtr = ModeController::getInstance()->updateMode();
        
        //update_scanlines(currentModePtr);
        DviDriver::getInstance()->updateScanlines(currentModePtr->fgBuffer(),
                                                  currentModePtr->bgBuffer());

        bool enterState = ButtonEnter.update();
        bool dismissState = ButtonDismiss.update();
        currentModePtr->update(RotarySwitchLeft.takeValue(),
                               -RotarySwitchRight.takeValue(),
                               enterState, 
                               dismissState);
    }
}
