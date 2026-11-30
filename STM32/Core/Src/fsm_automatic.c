#include "fsm_automatic.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_automatic_run(void) {
    int manual_state;
    switch (status) {
        case AUTO_RED1_GREEN2:
            manual_state = MAN_RED1_GREEN2;
            break;

        case AUTO_RED1_AMBER2:
            manual_state = MAN_RED1_AMBER2;
            break;

        case AUTO_GREEN1_RED2:
            manual_state = MAN_GREEN1_RED2;
            break;

        case AUTO_AMBER1_RED2:
            manual_state = MAN_AMBER1_RED2;
            break;

        default:
            return;
    }

    /* Switch to manual mode */
    if (isButtonPressed(BUTTON_1))
    {
        status = manual_state;
        setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS);
        return;
    }

    /* Update countdown every second */
    if (!isTimerExpired(TIMER_COUNTDOWN))
        return;

    setTimer(TIMER_COUNTDOWN, 1000);

    if (countdown1 > 0) countdown1--;
    if (countdown2 > 0) countdown2--;

    /* Automatic state transitions */
    switch (status)
    {
        case AUTO_RED1_GREEN2:

            if (countdown2 == 0)
            {
                status = AUTO_RED1_AMBER2;
                countdown2 = time_amber;

                traffic_set(2, AMBER);
            }
            break;

        case AUTO_RED1_AMBER2:

            if (countdown2 == 0)
            {
                /* Stop road 2 before enabling road 1 */
                traffic_set(2, RED);
                traffic_set(1, GREEN);

                status = AUTO_GREEN1_RED2;

                countdown1 = time_green;
                countdown2 = time_red;
            }
            break;

        case AUTO_GREEN1_RED2:

            if (countdown1 == 0)
            {
                status = AUTO_AMBER1_RED2;
                countdown1 = time_amber;

                traffic_set(1, AMBER);
            }
            break;

        case AUTO_AMBER1_RED2:

            if (countdown1 == 0)
            {
                /* Stop road 1 before enabling road 2 */
                traffic_set(1, RED);
                traffic_set(2, GREEN);

                status = AUTO_RED1_GREEN2;

                countdown1 = time_red;
                countdown2 = time_green;
            }
            break;

        default:
            break;
    }
}
