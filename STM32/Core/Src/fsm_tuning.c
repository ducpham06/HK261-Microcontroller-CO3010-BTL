#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_tuning_run(void) {
    switch (status) {
        case TUNE_RED:
            // TODO: TIMER_BLINK expired: restart it, blink_on = !blink_on, both roads RED or LIGHT_OFF
            // TODO: BTN_2 press or long press: tune_value + 1 (99 -> 1); BTN_4 press or long press: tune_value - 1 (1 -> 99)
            // TODO: BTN_3: save if valid (needs tune_value > time_amber: time_red = tune_value, time_green = time_red - time_amber); then tune_value = the stored value
            // TODO: BTN_1 -> TUNE_AMBER: tune_value = time_amber, blink_on = 1, both roads AMBER, restart TIMER_BLINK (unsaved value dropped)
            break;

        case TUNE_AMBER:
            // TODO: TIMER_BLINK expired: restart it, blink_on = !blink_on, both roads AMBER or LIGHT_OFF
            // TODO: BTN_2 press or long press: tune_value + 1 (99 -> 1); BTN_4 press or long press: tune_value - 1 (1 -> 99)
            // TODO: BTN_3: save if valid (needs tune_value < time_red: time_amber = tune_value, time_green = time_red - time_amber); then tune_value = the stored value
            // TODO: BTN_1 -> TUNE_GREEN: tune_value = time_green, blink_on = 1, both roads GREEN, restart TIMER_BLINK (unsaved value dropped)
            break;

        case TUNE_GREEN:
            // TODO: TIMER_BLINK expired: restart it, blink_on = !blink_on, both roads GREEN or LIGHT_OFF
            // TODO: BTN_2 press or long press: tune_value + 1 (99 -> 1); BTN_4 press or long press: tune_value - 1 (1 -> 99)
            // TODO: BTN_3: save if valid (needs time_amber + tune_value <= 99: time_green = tune_value, time_red = time_amber + time_green); then tune_value = the stored value
            // TODO: BTN_1 -> AUTO_RED1_GREEN2: countdown1 = time_red, countdown2 = time_green, traffic_set(1, RED), traffic_set(2, GREEN), setTimer(TIMER_COUNTDOWN, 1000) (unsaved value dropped)
            break;

        default:
            break;
    }
}
