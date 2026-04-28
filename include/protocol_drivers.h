#ifndef PROTOCOL_DRIVERS_H
#define PROTOCOL_DRIVERS_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    PROTOCOL_STATUS_OK = 0,
    PROTOCOL_STATUS_ERROR = -1
} protocol_status_t;

typedef enum {
    PROTOCOL_BACKEND_MOCK = 0,
    PROTOCOL_BACKEND_EMBEDDED = 1
} protocol_backend_t;

typedef struct {
    int (*send)(void *context, const uint8_t *data, size_t length);
    int (*receive)(void *context, uint8_t *data, size_t length);
} uart_ops_t;

typedef struct {
    uint32_t baud_rate;
    protocol_backend_t backend;
    const uart_ops_t *ops;
    void *context;
} uart_driver_t;

protocol_status_t uart_init(uart_driver_t *driver);
int uart_write(uart_driver_t *driver, const uint8_t *data, size_t length);
int uart_read(uart_driver_t *driver, uint8_t *data, size_t length);

typedef struct {
    int (*transfer)(void *context, const uint8_t *tx, uint8_t *rx, size_t length);
} spi_ops_t;

typedef struct {
    uint32_t clock_hz;
    protocol_backend_t backend;
    const spi_ops_t *ops;
    void *context;
} spi_driver_t;

protocol_status_t spi_init(spi_driver_t *driver);
int spi_transfer(spi_driver_t *driver, const uint8_t *tx, uint8_t *rx, size_t length);

typedef struct {
    int (*write_read)(void *context,
                      uint8_t address,
                      const uint8_t *tx,
                      size_t tx_length,
                      uint8_t *rx,
                      size_t rx_length);
} i2c_ops_t;

typedef struct {
    uint32_t bus_hz;
    protocol_backend_t backend;
    const i2c_ops_t *ops;
    void *context;
} i2c_driver_t;

protocol_status_t i2c_init(i2c_driver_t *driver);
int i2c_write_read(i2c_driver_t *driver,
                   uint8_t address,
                   const uint8_t *tx,
                   size_t tx_length,
                   uint8_t *rx,
                   size_t rx_length);

typedef struct {
    int (*send)(void *context, uint32_t id, const uint8_t *data, size_t length);
    int (*receive)(void *context, uint32_t *id, uint8_t *data, size_t length);
} can_ops_t;

typedef struct {
    uint32_t bit_rate;
    protocol_backend_t backend;
    const can_ops_t *ops;
    void *context;
} can_driver_t;

protocol_status_t can_init(can_driver_t *driver);
int can_send_frame(can_driver_t *driver, uint32_t id, const uint8_t *data, size_t length);
int can_receive_frame(can_driver_t *driver, uint32_t *id, uint8_t *data, size_t length);

typedef struct {
    int (*send)(void *context, uint8_t id, const uint8_t *data, size_t length);
} lin_ops_t;

typedef struct {
    uint32_t bit_rate;
    protocol_backend_t backend;
    const lin_ops_t *ops;
    void *context;
} lin_driver_t;

protocol_status_t lin_init(lin_driver_t *driver);
int lin_publish_frame(lin_driver_t *driver, uint8_t id, const uint8_t *data, size_t length);

typedef struct {
    int (*send)(void *context, const char *endpoint, const uint8_t *data, size_t length);
    int (*receive)(void *context, const char *endpoint, uint8_t *data, size_t length);
} socket_ops_t;

typedef struct {
    protocol_backend_t backend;
    const socket_ops_t *ops;
    void *context;
} ethernet_driver_t;

protocol_status_t ethernet_init(ethernet_driver_t *driver);
int ethernet_send(ethernet_driver_t *driver, const char *endpoint, const uint8_t *data, size_t length);
int ethernet_receive(ethernet_driver_t *driver, const char *endpoint, uint8_t *data, size_t length);

typedef struct {
    int (*transfer)(void *context,
                    uint8_t endpoint,
                    const uint8_t *tx,
                    uint8_t *rx,
                    size_t length);
} usb_ops_t;

typedef struct {
    protocol_backend_t backend;
    const usb_ops_t *ops;
    void *context;
} usb_driver_t;

protocol_status_t usb_init(usb_driver_t *driver);
int usb_transfer(usb_driver_t *driver, uint8_t endpoint, const uint8_t *tx, uint8_t *rx, size_t length);

typedef struct {
    uart_driver_t *uart_link;
    uint8_t slave_id;
} modbus_driver_t;

protocol_status_t modbus_init(modbus_driver_t *driver);
int modbus_rtu_exchange(modbus_driver_t *driver,
                        const uint8_t *request,
                        size_t request_length,
                        uint8_t *response,
                        size_t response_length);

typedef struct {
    int (*send)(void *context, const char *name, const uint8_t *data, size_t length);
    int (*receive)(void *context, const char *name, uint8_t *data, size_t length);
} radio_ops_t;

typedef struct {
    const char *name;
    protocol_backend_t backend;
    const radio_ops_t *ops;
    void *context;
} ble_driver_t;

typedef struct {
    const char *name;
    protocol_backend_t backend;
    const radio_ops_t *ops;
    void *context;
} zigbee_driver_t;

typedef struct {
    const char *name;
    protocol_backend_t backend;
    const radio_ops_t *ops;
    void *context;
} lora_driver_t;

protocol_status_t ble_init(ble_driver_t *driver);
int ble_send(ble_driver_t *driver, const uint8_t *data, size_t length);
int ble_receive(ble_driver_t *driver, uint8_t *data, size_t length);

protocol_status_t zigbee_init(zigbee_driver_t *driver);
int zigbee_send(zigbee_driver_t *driver, const uint8_t *data, size_t length);
int zigbee_receive(zigbee_driver_t *driver, uint8_t *data, size_t length);

protocol_status_t lora_init(lora_driver_t *driver);
int lora_send(lora_driver_t *driver, const uint8_t *data, size_t length);
int lora_receive(lora_driver_t *driver, uint8_t *data, size_t length);

typedef struct {
    protocol_backend_t backend;
    const socket_ops_t *ops;
    void *context;
    const char *ssid;
    const char *security;
} wifi_driver_t;

protocol_status_t wifi_init(wifi_driver_t *driver);
int wifi_join(wifi_driver_t *driver);
int wifi_send(wifi_driver_t *driver, const char *endpoint, const uint8_t *data, size_t length);
int wifi_receive(wifi_driver_t *driver, const char *endpoint, uint8_t *data, size_t length);

typedef struct {
    ethernet_driver_t *transport;
    const char *broker_uri;
    const char *client_id;
} mqtt_driver_t;

protocol_status_t mqtt_init(mqtt_driver_t *driver);
int mqtt_connect(mqtt_driver_t *driver, const uint8_t *packet, size_t length, uint8_t *ack, size_t ack_length);
int mqtt_publish(mqtt_driver_t *driver, const uint8_t *packet, size_t length);

#endif
