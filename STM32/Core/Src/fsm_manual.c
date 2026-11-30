#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

void fsm_manual_run(void) {
    int auto_state;
    int next_state;
    int next_count1;
    int next_count2;

    switch (status) {
        case MAN_RED1_GREEN2:
            auto_state = AUTO_RED1_GREEN2;
            next_state = MAN_RED1_AMBER2;
            next_count1 = time_red;
            next_count2 = time_green;
            break;

        case MAN_RED1_AMBER2:
            auto_state = AUTO_RED1_AMBER2;
            next_state = MAN_GREEN1_RED2;
            next_count1 = time_amber;
            next_count2 = time_amber;
            break;

        case MAN_GREEN1_RED2:
            auto_state = AUTO_GREEN1_RED2;
            next_state = MAN_AMBER1_RED2;
            next_count1 = time_green;
            next_count2 = time_red;
            break;

        case MAN_AMBER1_RED2:
            auto_state = AUTO_AMBER1_RED2;
            next_state = MAN_RED1_GREEN2;
            next_count1 = time_amber;
            next_count2 = time_amber;
            break;

        default:
            return;
    }
    /* BTN_1: Switch to tuning mode */
    if (isButtonPressed(BUTTON_1))
    {
        traffic_set(1, RED);
        traffic_set(2, RED);

        tune_value = time_red;
        blink_on = 1;

        setTimer(TIMER_MANUAL, 0);
        setTimer(TIMER_COUNTDOWN, 0);
        setTimer(TIMER_BLINK, BLINK_TOGGLE_MS);

        /* Discard pending button events */
        (void)isButtonPressed(BUTTON_2);
        (void)isButtonPressed(BUTTON_3);
        (void)isButtonPressed(BUTTON_4);
        (void)isButtonLongPressed(BUTTON_2);
        (void)isButtonLongPressed(BUTTON_4);

        status = TUNE_RED;
        return;
    }

    /* BTN_2: Change traffic light state */
    if (isButtonPressed(BUTTON_2))
    {
        switch (next_state)
        {
            case MAN_RED1_AMBER2:
                traffic_set(2, AMBER);
                break;

            case MAN_GREEN1_RED2:
                traffic_set(2, RED);
                traffic_set(1, GREEN);
                break;

            case MAN_AMBER1_RED2:
                traffic_set(1, AMBER);
                break;

            case MAN_RED1_GREEN2:
                traffic_set(1, RED);
                traffic_set(2, GREEN);
                break;
        }

        status = next_state;

        setTimer(TIMER_MANUAL, MANUAL_TIMEOUT_MS);
        return;
    }

    /* Return to automatic mode after 10 seconds */
    if (isTimerExpired(TIMER_MANUAL))
    {
        countdown1 = next_count1;
        countdown2 = next_count2;

        setTimer(TIMER_COUNTDOWN, 1000);

        status = auto_state;
    }
}
