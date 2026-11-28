#include "main.h"
#include "dht20.h"
#include "global.h"

// TODO: confirm with the I2C scan (step 3.4); HAL wants it shifted left by 1
#define DHT20_ADDR          (0x38 << 1)

extern I2C_HandleTypeDef hi2c1;

void dht20_init(void) {
    // TODO: after power-up, read the status byte and check it per the datasheet
}

void dht20_trigger(void) {
    // TODO: send the measure command (0xAC, 0x33, 0x00).
    // Do not wait here: add dht20_read as a one-shot task about 80 ms later.
}

void dht20_read(void) {
    // TODO: read 7 bytes, check the busy bit, then convert (20-bit raw values):
    //   humidity    = raw_h * 100 / 2^20      (%)
    //   temperature = raw_t * 200 / 2^20 - 50 (deg C)
    //   store them in tenths in the globals temperature / humidity
}
