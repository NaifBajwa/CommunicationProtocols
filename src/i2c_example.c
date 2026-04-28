#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a register read on a shared I2C sensor-style device. */
int main(void)
{
    /* 0x0F is commonly used as a WHO_AM_I or identification register on many
     * sensors, so it is a recognizable example register for a first read. */
    const uint8_t reg = 0x0Fu;

    /* Two bytes gives the example room to show a compact register payload
     * without overcomplicating the read transaction. */
    uint8_t value[2] = { 0 };

    /* 400 kHz corresponds to I2C Fast-mode, a typical production setting for
     * sensors once a board is past the very first 100 kHz smoke tests. */
    i2c_driver_t i2c = { 400000u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("I2C");
    protocol_step("Read a sensor identification register over I2C.");
    if (i2c_init(&i2c) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* 0x68 is a widely seen 7-bit sensor address, which makes the example feel
     * similar to real IMU or RTC integration work. */
    i2c_write_read(&i2c, 0x68u, &reg, 1u, value, sizeof(value));
    return 0;
}
