#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "lcd.h"

// Tuning: edit tune_value, save only valid values (time_red = time_amber + time_green)
// No HAL calls here: use traffic_set, isButtonPressed, setTimer/isTimerExpired, lcd_*.
void fsm_tuning_run(void) {
    switch (status) {
        case TUNE_RED:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case TUNE_AMBER:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        case TUNE_GREEN:
            // TODO: outputs (traffic_set, LCD), events (timer, buttons), transition
            break;

        default:
            break;
    }
}
