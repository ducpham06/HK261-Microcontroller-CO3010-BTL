#include "main.h"
#include "button.h"

// TODO: confirm with step 3.3. Pull-up buttons read GPIO_PIN_RESET while pressed.
#define PRESSED             GPIO_PIN_RESET
#define RELEASED            GPIO_PIN_SET

#define TICKS_1S            100     // button_read runs every 10 ms
#define TICKS_500MS         50

static GPIO_TypeDef *const button_port[NUM_OF_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port, BTN_USER_GPIO_Port
};
static const uint16_t button_pin[NUM_OF_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin, BTN_USER_Pin
};

static GPIO_PinState key_reg0[NUM_OF_BUTTONS] = {RELEASED, RELEASED, RELEASED, RELEASED, RELEASED};
static GPIO_PinState key_reg1[NUM_OF_BUTTONS] = {RELEASED, RELEASED, RELEASED, RELEASED, RELEASED};
static GPIO_PinState key_reg2[NUM_OF_BUTTONS] = {RELEASED, RELEASED, RELEASED, RELEASED, RELEASED};
static GPIO_PinState stable_state[NUM_OF_BUTTONS] = {RELEASED, RELEASED, RELEASED, RELEASED, RELEASED};
static int hold_counter[NUM_OF_BUTTONS];
static int press_flag[NUM_OF_BUTTONS];
static int long_press_flag[NUM_OF_BUTTONS];

void button_read(void) {
    for (int i = 0; i < NUM_OF_BUTTONS; i++) {
        // Presses nobody read in the previous tick are dropped
        press_flag[i] = 0;
        long_press_flag[i] = 0;

        key_reg0[i] = key_reg1[i];
        key_reg1[i] = key_reg2[i];
        key_reg2[i] = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);
        if (key_reg0[i] != key_reg1[i] || key_reg1[i] != key_reg2[i]) continue;   // Bouncing

        GPIO_PinState last_state = stable_state[i];
        stable_state[i] = key_reg2[i];
        if (key_reg2[i] == RELEASED) continue;

        if (last_state == RELEASED) {               // New press
            press_flag[i] = 1;
            hold_counter[i] = TICKS_1S;
            continue;
        }

        hold_counter[i]--;                          // Still held
        if (hold_counter[i] > 0) continue;
        long_press_flag[i] = 1;                     // After 1 s, then every 500 ms
        hold_counter[i] = TICKS_500MS;
    }
}

int isButtonPressed(int index) {
    if (press_flag[index] == 0) return 0;
    press_flag[index] = 0;
    return 1;
}

int isButtonLongPressed(int index) {
    if (long_press_flag[index] == 0) return 0;
    long_press_flag[index] = 0;
    return 1;
}
