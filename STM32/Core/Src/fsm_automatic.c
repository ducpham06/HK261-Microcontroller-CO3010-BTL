#include "fsm_automatic.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "lcd.h"

// Automatic: RED1_GREEN2 -> RED1_AMBER2 -> GREEN1_RED2 -> AMBER1_RED2, on TIMER_COUNTDOWN
// No HAL calls here: use traffic_set, isButtonPressed, setTimer/isTimerExpired, lcd_*.
void fsm_automatic_run(void) {
    switch (status) {
        case AUTO_RED1_GREEN2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case AUTO_RED1_AMBER2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case AUTO_GREEN1_RED2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case AUTO_AMBER1_RED2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        default:
            break;
    }
}
