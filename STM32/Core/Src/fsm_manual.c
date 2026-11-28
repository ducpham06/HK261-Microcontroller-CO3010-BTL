#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "lcd.h"

// Manual: a button steps through the light states; never two greens
// No HAL calls here: use traffic_set, isButtonPressed, setTimer/isTimerExpired, lcd_*.
void fsm_manual_run(void) {
    switch (status) {
        case MAN_RED1_GREEN2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case MAN_RED1_AMBER2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case MAN_GREEN1_RED2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case MAN_AMBER1_RED2:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        default:
            break;
    }
}
