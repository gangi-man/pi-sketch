#include <stdio.h>
#include "devices/button.h"
#include "devices/dvi_driver.h"
#include "devices/rotary_encoder.h"
#include "mode/mode_controller.h"


Button ButtonDismiss(20);
Button ButtonEnter(26);
RotaryEncoder RotarySwitchLeft(0, 21, 22);
RotaryEncoder RotarySwitchRight(1, 27, 28);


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
