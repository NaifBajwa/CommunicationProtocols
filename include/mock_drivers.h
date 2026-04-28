#ifndef MOCK_DRIVERS_H
#define MOCK_DRIVERS_H

#include <stddef.h>
#include <stdint.h>

void mock_log_bytes(const char *label, const uint8_t *data, size_t length);

int mock_uart_send(const uint8_t *data, size_t length);
int mock_uart_receive(uint8_t *data, size_t length);

int mock_spi_transfer(const uint8_t *tx, uint8_t *rx, size_t length);

int mock_i2c_write_read(uint8_t address,
                        const uint8_t *tx,
                        size_t tx_length,
                        uint8_t *rx,
                        size_t rx_length);

int mock_can_send(uint32_t id, const uint8_t *data, size_t length);
int mock_can_receive(uint32_t *id, uint8_t *data, size_t length);

int mock_lin_send(uint8_t id, const uint8_t *data, size_t length);

int mock_socket_send(const char *endpoint, const uint8_t *data, size_t length);
int mock_socket_receive(const char *endpoint, uint8_t *data, size_t length);

int mock_usb_transfer(uint8_t endpoint, const uint8_t *tx, uint8_t *rx, size_t length);

int mock_radio_send(const char *radio_name, const uint8_t *data, size_t length);
int mock_radio_receive(const char *radio_name, uint8_t *data, size_t length);

#endif
