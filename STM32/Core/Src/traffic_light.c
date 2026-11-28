#include "main.h"
#include "traffic_light.h"

void traffic_set(int road, int color) {
    // TODO: signal pair (A, B) for each color, from the table in step 3.2
    GPIO_PinState a = GPIO_PIN_RESET;
    GPIO_PinState b = GPIO_PIN_RESET;
    switch (color) {
        case RED:       /* TODO: a = ...; b = ...; */ break;
        case AMBER:     /* TODO */ break;
        case GREEN:     /* TODO */ break;
        case LIGHT_OFF: /* TODO */ break;
    }

    // TODO: write the pair to the road's pins (User Labels from the .ioc)
    //   road 1: TL1_A (D3), TL1_B (D4)    road 2: TL2_A (D5), TL2_B (D6)
    //   e.g. HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, a);
    (void)road;
    (void)a;
    (void)b;
}
