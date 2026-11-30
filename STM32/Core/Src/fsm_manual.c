#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_manual_run(void) {
    switch (status) {
        case MAN_RED1_GREEN2:
            // TODO: BTN_1 -> TUNE_RED: tune_value = time_red, blink_on = 1, both roads RED, setTimer(TIMER_BLINK, BLINK_TOGGLE_MS)
            // TODO: BTN_2 -> MAN_RED1_AMBER2: traffic_set(2, AMBER) (set the light that changes), restart TIMER_MANUAL
            // TODO: TIMER_MANUAL expired (10 s idle) -> AUTO_RED1_GREEN2: countdown1 = time_red, countdown2 = time_green, setTimer(TIMER_COUNTDOWN, 1000)
            break;

        case MAN_RED1_AMBER2:
            // TODO: BTN_1 -> TUNE_RED: tune_value = time_red, blink_on = 1, both roads RED, setTimer(TIMER_BLINK, BLINK_TOGGLE_MS)
            // TODO: BTN_2 -> MAN_GREEN1_RED2: traffic_set(2, RED) first, then traffic_set(1, GREEN) (set the light that changes), restart TIMER_MANUAL
            // TODO: TIMER_MANUAL expired (10 s idle) -> AUTO_RED1_AMBER2: countdown1 = time_amber, countdown2 = time_amber, setTimer(TIMER_COUNTDOWN, 1000)
            break;

        case MAN_GREEN1_RED2:
            // TODO: BTN_1 -> TUNE_RED: tune_value = time_red, blink_on = 1, both roads RED, setTimer(TIMER_BLINK, BLINK_TOGGLE_MS)
            // TODO: BTN_2 -> MAN_AMBER1_RED2: traffic_set(1, AMBER) (set the light that changes), restart TIMER_MANUAL
            // TODO: TIMER_MANUAL expired (10 s idle) -> AUTO_GREEN1_RED2: countdown1 = time_green, countdown2 = time_red, setTimer(TIMER_COUNTDOWN, 1000)
            break;

        case MAN_AMBER1_RED2:
            // TODO: BTN_1 -> TUNE_RED: tune_value = time_red, blink_on = 1, both roads RED, setTimer(TIMER_BLINK, BLINK_TOGGLE_MS)
            // TODO: BTN_2 -> MAN_RED1_GREEN2: traffic_set(1, RED) first, then traffic_set(2, GREEN) (set the light that changes), restart TIMER_MANUAL
            // TODO: TIMER_MANUAL expired (10 s idle) -> AUTO_AMBER1_RED2: countdown1 = time_amber, countdown2 = time_amber, setTimer(TIMER_COUNTDOWN, 1000)
            break;

        default:
            break;
    }
}
