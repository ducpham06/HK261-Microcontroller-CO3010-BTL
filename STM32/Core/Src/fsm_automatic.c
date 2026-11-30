#include "fsm_automatic.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_automatic_run(void) {
    switch (status) {
        case AUTO_RED1_GREEN2:
            // TODO: BTN_1 -> MAN_RED1_GREEN2 (lights unchanged), setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS)
            // TODO: every 1 s (TIMER_COUNTDOWN): countdown1--, countdown2--, restart the timer
            // TODO: countdown2 == 0 -> AUTO_RED1_AMBER2: countdown2 = time_amber, traffic_set(2, AMBER)
            break;

        case AUTO_RED1_AMBER2:
            // TODO: BTN_1 -> MAN_RED1_AMBER2 (lights unchanged), setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS)
            // TODO: every 1 s: countdown1--, countdown2--, restart the timer
            // TODO: countdown2 == 0 -> AUTO_GREEN1_RED2: countdown1 = time_green, countdown2 = time_red,
            // TODO:       traffic_set(2, RED) first, then traffic_set(1, GREEN)
            break;

        case AUTO_GREEN1_RED2:
            // TODO: BTN_1 -> MAN_GREEN1_RED2 (lights unchanged), setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS)
            // TODO: every 1 s: countdown1--, countdown2--, restart the timer
            // TODO: countdown1 == 0 -> AUTO_AMBER1_RED2: countdown1 = time_amber, traffic_set(1, AMBER)
            break;

        case AUTO_AMBER1_RED2:
            // TODO: BTN_1 -> MAN_AMBER1_RED2 (lights unchanged), setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS)
            // TODO: every 1 s: countdown1--, countdown2--, restart the timer
            // TODO: countdown1 == 0 -> AUTO_RED1_GREEN2: countdown1 = time_red, countdown2 = time_green,
            // TODO:       traffic_set(1, RED) first, then traffic_set(2, GREEN)
            break;

        default:
            break;
    }
}
