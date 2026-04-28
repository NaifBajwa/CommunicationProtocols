#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a common SPI memory transaction: read the flash JEDEC ID. */
int main(void)
{
    /* 0x9F is the standard JEDEC Read ID command used by many SPI flash chips.
     * The trailing zeros provide the extra clock cycles needed to shift back
     * the manufacturer and device ID bytes from the peripheral. */
    const uint8_t tx[] = { 0x9F, 0x00, 0x00, 0x00 };
    uint8_t rx[ARRAY_SIZE(tx)] = { 0 };

    /* 1 MHz is a conservative clock that usually works during early bring-up
     * before pushing the peripheral toward its maximum supported speed. */
    spi_driver_t spi = { 1000000u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("SPI");
    protocol_step("Read a JEDEC ID from an SPI flash device.");
    if (spi_init(&spi) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* RX is the same size as TX because SPI always shifts data in and out at
     * the same time for each generated clock edge. */
    spi_transfer(&spi, tx, rx, ARRAY_SIZE(tx));
    return 0;
}
