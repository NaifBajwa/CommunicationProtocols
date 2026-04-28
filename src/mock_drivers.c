#include "mock_drivers.h"

#include <stdio.h>
#include <string.h>

void mock_log_bytes(const char *label, const uint8_t *data, size_t length)
{
    size_t i;

    printf("%s", label);
    for (i = 0; i < length; ++i) {
        printf("%02X ", data[i]);
    }
    printf("\n");
}

int mock_uart_send(const uint8_t *data, size_t length)
{
    mock_log_bytes("[uart tx] ", data, length);
    return (int)length;
}

int mock_uart_receive(uint8_t *data, size_t length)
{
    const uint8_t demo[] = { 'O', 'K', '\r', '\n' };
    size_t copy = length < sizeof(demo) ? length : sizeof(demo);

    memcpy(data, demo, copy);
    mock_log_bytes("[uart rx] ", data, copy);
    return (int)copy;
}

int mock_spi_transfer(const uint8_t *tx, uint8_t *rx, size_t length)
{
    size_t i;

    mock_log_bytes("[spi tx] ", tx, length);
    for (i = 0; i < length; ++i) {
        rx[i] = (uint8_t)(tx[i] ^ 0xAAu);
    }
    mock_log_bytes("[spi rx] ", rx, length);
    return (int)length;
}

int mock_i2c_write_read(uint8_t address,
                        const uint8_t *tx,
                        size_t tx_length,
                        uint8_t *rx,
                        size_t rx_length)
{
    size_t i;

    printf("[i2c addr] 0x%02X\n", address);
    mock_log_bytes("[i2c wr] ", tx, tx_length);
    for (i = 0; i < rx_length; ++i) {
        rx[i] = (uint8_t)(0x30u + i);
    }
    mock_log_bytes("[i2c rd] ", rx, rx_length);
    return (int)(tx_length + rx_length);
}

int mock_can_send(uint32_t id, const uint8_t *data, size_t length)
{
    printf("[can id] 0x%03lX\n", (unsigned long)id);
    mock_log_bytes("[can tx] ", data, length);
    return (int)length;
}

int mock_can_receive(uint32_t *id, uint8_t *data, size_t length)
{
    static const uint8_t frame[] = { 0x11, 0x22, 0x33, 0x44 };
    size_t copy = length < sizeof(frame) ? length : sizeof(frame);

    *id = 0x321u;
    memcpy(data, frame, copy);
    printf("[can id] 0x%03lX\n", (unsigned long)*id);
    mock_log_bytes("[can rx] ", data, copy);
    return (int)copy;
}

int mock_lin_send(uint8_t id, const uint8_t *data, size_t length)
{
    printf("[lin id] 0x%02X\n", id);
    mock_log_bytes("[lin tx] ", data, length);
    return (int)length;
}

int mock_socket_send(const char *endpoint, const uint8_t *data, size_t length)
{
    printf("[net send] %s\n", endpoint);
    mock_log_bytes("[net tx] ", data, length);
    return (int)length;
}

int mock_socket_receive(const char *endpoint, uint8_t *data, size_t length)
{
    const uint8_t payload[] = { 'A', 'C', 'K' };
    size_t copy = length < sizeof(payload) ? length : sizeof(payload);

    printf("[net recv] %s\n", endpoint);
    memcpy(data, payload, copy);
    mock_log_bytes("[net rx] ", data, copy);
    return (int)copy;
}

int mock_usb_transfer(uint8_t endpoint, const uint8_t *tx, uint8_t *rx, size_t length)
{
    size_t i;

    printf("[usb ep] 0x%02X\n", endpoint);
    mock_log_bytes("[usb tx] ", tx, length);
    for (i = 0; i < length; ++i) {
        rx[i] = (uint8_t)(tx[i] + 1u);
    }
    mock_log_bytes("[usb rx] ", rx, length);
    return (int)length;
}

int mock_radio_send(const char *radio_name, const uint8_t *data, size_t length)
{
    printf("[radio] %s\n", radio_name);
    mock_log_bytes("[radio tx] ", data, length);
    return (int)length;
}

int mock_radio_receive(const char *radio_name, uint8_t *data, size_t length)
{
    const uint8_t message[] = { 0xBE, 0xEF, 0x01, 0x02 };
    size_t copy = length < sizeof(message) ? length : sizeof(message);

    printf("[radio] %s\n", radio_name);
    memcpy(data, message, copy);
    mock_log_bytes("[radio rx] ", data, copy);
    return (int)copy;
}
