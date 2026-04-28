#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a compact Modbus RTU exchange layered on a serial link. */
int main(void)
{
    /* This RTU request uses:
     * - slave ID 0x01
     * - function 0x03 for Read Holding Registers
     * - starting address 0x0010
     * - quantity 0x0002
     * - CRC bytes at the end
     * It is a classic first diagnostic read when proving a Modbus device path. */
    const uint8_t modbus_rtu_request[] = { 0x01, 0x03, 0x00, 0x10, 0x00, 0x02, 0xC5, 0xCE };

    /* Sixteen bytes leaves room for address, function, byte count, returned
     * register data, and CRC in the mock response. */
    uint8_t modbus_response[16] = { 0 };

    /* 19.2 kbit/s is a common Modbus RTU serial setting, especially on legacy
     * field devices and RS-485 links. */
    uart_driver_t uart = { 19200u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    /* Slave ID 0x01 is the most familiar example address in Modbus tutorials
     * and lab setups, so it makes the demo readable at a glance. */
    modbus_driver_t modbus = { &uart, 0x01u };

    protocol_banner("Modbus");
    /* Modbus RTU layers on top of UART, so composition is clearer than direct byte pushing. */
    protocol_step("Query holding registers using a Modbus RTU-style frame over UART.");
    if (uart_init(&uart) != PROTOCOL_STATUS_OK || modbus_init(&modbus) != PROTOCOL_STATUS_OK) {
        return 1;
    }
    modbus_rtu_exchange(&modbus, modbus_rtu_request, ARRAY_SIZE(modbus_rtu_request),
                        modbus_response, sizeof(modbus_response));
    return 0;
}
