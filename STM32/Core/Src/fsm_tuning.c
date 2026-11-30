#include "fsm_tuning.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"

/* Get the currently saved duration */
static int tuning_stored_value(void)
{
    switch (status)
    {
        case TUNE_RED:
            return time_red;

        case TUNE_AMBER:
            return time_amber;

        case TUNE_GREEN:
            return time_green;

        default:
            return 0;
    }
}

/* Validate and save the edited duration */
static void tuning_save(void)
{
    if (tune_value >= 1 && tune_value <= 99)
    {
        switch (status)
        {
            case TUNE_RED:

                if (tune_value > time_amber)
                {
                    time_red = tune_value;
                    time_green = time_red - time_amber;
                }
                break;

            case TUNE_AMBER:

                if (tune_value < time_red)
                {
                    time_amber = tune_value;
                    time_green = time_red - time_amber;
                }
                break;

            case TUNE_GREEN:

                if (time_amber + tune_value <= 99)
                {
                    time_green = tune_value;
                    time_red = time_amber + time_green;
                }
                break;

            default:
                break;
        }
    }

    /* Restore the saved value if invalid */
    tune_value = tuning_stored_value();
}

void fsm_tuning_run(void) {
    if (status != TUNE_RED &&
        status != TUNE_AMBER &&
        status != TUNE_GREEN)
    {
        return;
    }
    traffic_set(1, RED);
    traffic_set(2, RED);

    setTimer(TIMER_BLINK, 0);
    blink_on = 1;

    int next = isButtonPressed(BUTTON_1);
    int save = isButtonPressed(BUTTON_3);

    int inc = isButtonPressed(BUTTON_2);
    int inc_long = isButtonLongPressed(BUTTON_2);

    int dec = isButtonPressed(BUTTON_4);
    int dec_long = isButtonLongPressed(BUTTON_4);

    if(next){
    switch (status) {
        case TUNE_RED:
            status = TUNE_AMBER;
            tune_value = time_amber;
            break;

        case TUNE_AMBER:
            status = TUNE_GREEN;
            tune_value = time_green;
            break;

        case TUNE_GREEN:
            /* Discard unsaved value */
            tune_value = time_green;
            blink_on = 0;

            /* Reset automatic countdown */
            countdown1 = time_red;
            countdown2 = time_green;

            /* Safe traffic light transition */
            traffic_set(1, RED);
            traffic_set(2, GREEN);

            /* Reset timers */
            setTimer(TIMER_MANUAL, 0);
            setTimer(TIMER_COUNTDOWN, 1000);

            status = AUTO_RED1_GREEN2;
            break;
        }
        return;
    }
    /* Button 3: Validate and save */
    if (save) {
        tuning_save();
        return;
    }
    /* BTN_2 and BTN_4: Press or long press */
    int increase = inc || inc_long;
    int decrease = dec || dec_long;

    if (increase && !decrease){
        tune_value = (tune_value >= 99) ? 1 : tune_value + 1;
    }
    else if (decrease && !increase){
        tune_value = (tune_value <= 1)  ? 99 : tune_value - 1;
    }
}
