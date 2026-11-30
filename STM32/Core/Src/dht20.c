#include "main.h"
#include "dht20.h"
#include "global.h"
#include "scheduler.h"

// 7-bit address 0x38 (confirm with the I2C scan, step 3.4), shifted left for HAL
#define DHT20_ADDR          (0x38 << 1)

extern I2C_HandleTypeDef hi2c1;

// Calibration reset from the sensor maker's sample code. Only needed when the
// status byte says the sensor is not calibrated.
static void dht20_reset_register(uint8_t reg) {
    uint8_t cmd[3] = {reg, 0x00, 0x00};
    uint8_t data[3] = {0, 0, 0};
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10);
    HAL_Delay(5);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, data, 3, 10);
    HAL_Delay(10);
    uint8_t restore[3] = {(uint8_t)(0xB0 | reg), data[1], data[2]};
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, restore, 3, 10);
}

// Call before the scheduler starts (it waits about 100 ms)
void dht20_init(void) {
    HAL_Delay(100);             // Sensor power-up

    uint8_t status = 0;
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, &status, 1, 10);
    if ((status & 0x18) == 0x18) return;    // Already calibrated

    dht20_reset_register(0x1B);
    dht20_reset_register(0x1C);
    dht20_reset_register(0x1E);
}

// Scheduler task (e.g. every 2 s): start a measurement, read it 80 ms later
void dht20_trigger(void) {
    uint8_t cmd[3] = {0xAC, 0x33, 0x00};
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10);
    SCH_Add_Task(dht20_read, 8, 0);
}

// CRC-8, polynomial 0x31, start value 0xFF (datasheet)
static uint8_t dht20_crc(const uint8_t *data, int length) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < length; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            crc = (uint8_t)((crc << 1) ^ (0x31 * (crc >> 7)));  // XOR 0x31 when the top bit was 1
        }
    }
    return crc;
}

// One-shot task added by dht20_trigger. Keeps the old values if the reading is bad.
void dht20_read(void) {
    uint8_t data[7];
    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, data, 7, 10) != HAL_OK) return;
    if (data[0] & 0x80) return;                         // Still measuring
    if (dht20_crc(data, 6) != data[6]) return;          // Corrupted

    // 20-bit raw values: humidity = raw * 100 / 2^20 %, temperature = raw * 200 / 2^20 - 50 C
    uint32_t raw_h = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
    uint32_t raw_t = (((uint32_t)data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

    // Stored in tenths (253 = 25.3)
    humidity = (int)((raw_h * 1000) >> 20);
    temperature = (int)((raw_t * 2000) >> 20) - 500;
}
