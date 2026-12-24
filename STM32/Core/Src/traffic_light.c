#include "main.h"
#include "traffic_light.h"
// Bit 0 = signal A, bit 1 = signal B.
// Signal pair that shows each color. Bit 0 = signal A, bit 1 = signal B.
#define CODE_OFF            0x0     // A = 0, B = 0
#define CODE_GREEN          0x1     // A = 1, B = 0
#define CODE_AMBER          0x2     // A = 0, B = 1
#define CODE_RED            0x3     // A = 1, B = 1

void traffic_set(int road, int color) {
    uint8_t code = CODE_OFF;
    switch (color) {
        case RED:   code = CODE_RED;   break;
        case AMBER: code = CODE_AMBER; break;
        case GREEN: code = CODE_GREEN; break;
    }

    GPIO_TypeDef *port = TL2_A_GPIO_Port;
    uint16_t pin_a = TL2_A_Pin;
    uint16_t pin_b = TL2_B_Pin;
    if (road == 1) port = TL1_A_GPIO_Port;
    if (road == 1) pin_a = TL1_A_Pin;
    if (road == 1) pin_b = TL1_B_Pin;

    uint16_t high = 0;
    if (code & 0x1) high |= pin_a;
    if (code & 0x2) high |= pin_b;
    uint16_t low = (pin_a | pin_b) & ~high;

    // A and B of a road are on the same port, so one write changes both at the
    // same instant and the light never shows an in-between combination
    port->BSRR = ((uint32_t)low << 16) | high;
}
