#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a minimal UART bring-up exchange using an AT-style command. */
int main(void)
{
    /* "AT+GMR" is a familiar modem-style query command often used during
     * bring-up because it returns firmware identification in a readable form. */
    const uint8_t command[] = "AT+GMR\r\n";

    /* Eight bytes is enough for the mock backend's short "OK" response while
     * still looking like a realistic small UART receive buffer. */
    uint8_t response[8] = { 0 };

    /* 115200 is a common default debug and module baud rate, so it makes the
     * demo feel like a real board console or AT-command peripheral. */
    uart_driver_t uart = { 115200u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("UART");
    /* The app logic stays portable because the driver owns the backend details. */
    protocol_step("Send an AT command during board bring-up.");
    if (uart_init(&uart) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* The command length excludes the string terminator because UART sends only
     * the on-the-wire command bytes plus the explicit CR/LF terminator. */
    uart_write(&uart, command, ARRAY_SIZE(command) - 1u);
    uart_read(&uart, response, sizeof(response));
    return 0;
}
