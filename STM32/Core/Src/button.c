#include "main.h"
#include "button.h"

// TODO: pressed level from step 3.3 (pull-up buttons usually read GPIO_PIN_RESET when pressed)
#define PRESSED             GPIO_PIN_RESET
#define RELEASED            GPIO_PIN_SET

static int pressFlag[NUM_OF_BUTTONS];
static int longPressFlag[NUM_OF_BUTTONS];

void button_read(void) {
    // TODO: for each button:
    //   - read the pin (User Labels from the .ioc, e.g. BTN_1_GPIO_Port / BTN_1_Pin)
    //   - accept a level only after 3 equal samples (debounce)
    //   - released -> pressed: pressFlag = 1
    //   - held 1 s: longPressFlag = 1, then again every 500 ms
    //   - clear flags nobody read in the previous tick
    (void)pressFlag;
    (void)longPressFlag;
}

int isButtonPressed(int index) {
    if (pressFlag[index] == 0) return 0;
    pressFlag[index] = 0;
    return 1;
}

int isButtonLongPressed(int index) {
    if (longPressFlag[index] == 0) return 0;
    longPressFlag[index] = 0;
    return 1;
}
