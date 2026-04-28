#include "protocol_drivers.h"
#include "mock_drivers.h"

/* Route a UART transmit request either to the desktop mock backend or to the
 * embedded callback table supplied by the board-specific integration layer. */
static int call_uart_send(const uart_driver_t *driver, const uint8_t *data, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_uart_send(data, length);
    }
    if (driver->ops != 0 && driver->ops->send != 0) {
        return driver->ops->send(driver->context, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route a UART receive request through the selected backend. */
static int call_uart_receive(const uart_driver_t *driver, uint8_t *data, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_uart_receive(data, length);
    }
    if (driver->ops != 0 && driver->ops->receive != 0) {
        return driver->ops->receive(driver->context, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route an SPI full-duplex transfer to the active backend. */
static int call_spi_transfer(const spi_driver_t *driver, const uint8_t *tx, uint8_t *rx, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_spi_transfer(tx, rx, length);
    }
    if (driver->ops != 0 && driver->ops->transfer != 0) {
        return driver->ops->transfer(driver->context, tx, rx, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route an I2C combined write/read transaction to the active backend. */
static int call_i2c_write_read(const i2c_driver_t *driver,
                               uint8_t address,
                               const uint8_t *tx,
                               size_t tx_length,
                               uint8_t *rx,
                               size_t rx_length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_i2c_write_read(address, tx, tx_length, rx, rx_length);
    }
    if (driver->ops != 0 && driver->ops->write_read != 0) {
        return driver->ops->write_read(driver->context, address, tx, tx_length, rx, rx_length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route a CAN frame transmission to the active backend. */
static int call_can_send(const can_driver_t *driver, uint32_t id, const uint8_t *data, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_can_send(id, data, length);
    }
    if (driver->ops != 0 && driver->ops->send != 0) {
        return driver->ops->send(driver->context, id, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route a CAN frame receive operation to the active backend. */
static int call_can_receive(const can_driver_t *driver, uint32_t *id, uint8_t *data, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_can_receive(id, data, length);
    }
    if (driver->ops != 0 && driver->ops->receive != 0) {
        return driver->ops->receive(driver->context, id, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route a LIN frame publication to the active backend. */
static int call_lin_send(const lin_driver_t *driver, uint8_t id, const uint8_t *data, size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_lin_send(id, data, length);
    }
    if (driver->ops != 0 && driver->ops->send != 0) {
        return driver->ops->send(driver->context, id, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route transport-style network sends such as Ethernet, Wi-Fi, or MQTT-over-
 * sockets through either the mock backend or an embedded socket callback. */
static int call_socket_send(const socket_ops_t *ops,
                            protocol_backend_t backend,
                            void *context,
                            const char *endpoint,
                            const uint8_t *data,
                            size_t length)
{
    if (backend == PROTOCOL_BACKEND_MOCK) {
        return mock_socket_send(endpoint, data, length);
    }
    if (ops != 0 && ops->send != 0) {
        return ops->send(context, endpoint, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route transport-style receives through the selected backend. */
static int call_socket_receive(const socket_ops_t *ops,
                               protocol_backend_t backend,
                               void *context,
                               const char *endpoint,
                               uint8_t *data,
                               size_t length)
{
    if (backend == PROTOCOL_BACKEND_MOCK) {
        return mock_socket_receive(endpoint, data, length);
    }
    if (ops != 0 && ops->receive != 0) {
        return ops->receive(context, endpoint, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route a USB endpoint transfer through the selected backend. */
static int call_usb_transfer(const usb_driver_t *driver,
                             uint8_t endpoint,
                             const uint8_t *tx,
                             uint8_t *rx,
                             size_t length)
{
    if (driver->backend == PROTOCOL_BACKEND_MOCK) {
        return mock_usb_transfer(endpoint, tx, rx, length);
    }
    if (driver->ops != 0 && driver->ops->transfer != 0) {
        return driver->ops->transfer(driver->context, endpoint, tx, rx, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route radio-style sends used by BLE, Zigbee, and LoRa through the selected
 * backend while keeping the protocol examples independent from the radio SDK. */
static int call_radio_send(const radio_ops_t *ops,
                           protocol_backend_t backend,
                           void *context,
                           const char *name,
                           const uint8_t *data,
                           size_t length)
{
    if (backend == PROTOCOL_BACKEND_MOCK) {
        return mock_radio_send(name, data, length);
    }
    if (ops != 0 && ops->send != 0) {
        return ops->send(context, name, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Route radio-style receives through the selected backend. */
static int call_radio_receive(const radio_ops_t *ops,
                              protocol_backend_t backend,
                              void *context,
                              const char *name,
                              uint8_t *data,
                              size_t length)
{
    if (backend == PROTOCOL_BACKEND_MOCK) {
        return mock_radio_receive(name, data, length);
    }
    if (ops != 0 && ops->receive != 0) {
        return ops->receive(context, name, data, length);
    }
    return PROTOCOL_STATUS_ERROR;
}

/* Validate the UART driver container before the example starts using it. */
protocol_status_t uart_init(uart_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a UART byte stream using the configured backend. */
int uart_write(uart_driver_t *driver, const uint8_t *data, size_t length)
{
    return call_uart_send(driver, data, length);
}

/* Read a UART byte stream using the configured backend. */
int uart_read(uart_driver_t *driver, uint8_t *data, size_t length)
{
    return call_uart_receive(driver, data, length);
}

/* Validate the SPI driver container before transfer calls begin. */
protocol_status_t spi_init(spi_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Execute a synchronous SPI transfer. */
int spi_transfer(spi_driver_t *driver, const uint8_t *tx, uint8_t *rx, size_t length)
{
    return call_spi_transfer(driver, tx, rx, length);
}

/* Validate the I2C driver container before bus transactions begin. */
protocol_status_t i2c_init(i2c_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Execute a combined I2C transaction, which is the common pattern for reading
 * a register-based peripheral. */
int i2c_write_read(i2c_driver_t *driver,
                   uint8_t address,
                   const uint8_t *tx,
                   size_t tx_length,
                   uint8_t *rx,
                   size_t rx_length)
{
    return call_i2c_write_read(driver, address, tx, tx_length, rx, rx_length);
}

/* Validate the CAN driver container before the node starts bus activity. */
protocol_status_t can_init(can_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send one CAN frame through the configured backend. */
int can_send_frame(can_driver_t *driver, uint32_t id, const uint8_t *data, size_t length)
{
    return call_can_send(driver, id, data, length);
}

/* Receive one CAN frame through the configured backend. */
int can_receive_frame(can_driver_t *driver, uint32_t *id, uint8_t *data, size_t length)
{
    return call_can_receive(driver, id, data, length);
}

/* Validate the LIN driver container before scheduled frame publication. */
protocol_status_t lin_init(lin_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Publish one LIN frame through the selected backend. */
int lin_publish_frame(lin_driver_t *driver, uint8_t id, const uint8_t *data, size_t length)
{
    return call_lin_send(driver, id, data, length);
}

/* Validate the Ethernet transport container. */
protocol_status_t ethernet_init(ethernet_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a payload through the Ethernet-oriented transport abstraction. */
int ethernet_send(ethernet_driver_t *driver, const char *endpoint, const uint8_t *data, size_t length)
{
    return call_socket_send(driver->ops, driver->backend, driver->context, endpoint, data, length);
}

/* Receive a payload through the Ethernet-oriented transport abstraction. */
int ethernet_receive(ethernet_driver_t *driver, const char *endpoint, uint8_t *data, size_t length)
{
    return call_socket_receive(driver->ops, driver->backend, driver->context, endpoint, data, length);
}

/* Validate the USB driver container. */
protocol_status_t usb_init(usb_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Execute a USB endpoint transfer through the selected backend. */
int usb_transfer(usb_driver_t *driver, uint8_t endpoint, const uint8_t *tx, uint8_t *rx, size_t length)
{
    return call_usb_transfer(driver, endpoint, tx, rx, length);
}

/* Validate that Modbus has a transport link beneath it, since Modbus itself is
 * an application protocol and not a standalone wire-level peripheral driver. */
protocol_status_t modbus_init(modbus_driver_t *driver)
{
    return (driver != 0 && driver->uart_link != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a Modbus RTU request over UART and wait for the reply frame. */
int modbus_rtu_exchange(modbus_driver_t *driver,
                        const uint8_t *request,
                        size_t request_length,
                        uint8_t *response,
                        size_t response_length)
{
    if (uart_write(driver->uart_link, request, request_length) < 0) {
        return PROTOCOL_STATUS_ERROR;
    }
    return uart_read(driver->uart_link, response, response_length);
}

/* Validate the BLE driver container before GAP or GATT activity begins. */
protocol_status_t ble_init(ble_driver_t *driver)
{
    return (driver != 0 && driver->name != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a BLE-related payload through the selected backend. */
int ble_send(ble_driver_t *driver, const uint8_t *data, size_t length)
{
    return call_radio_send(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Receive a BLE-related payload through the selected backend. */
int ble_receive(ble_driver_t *driver, uint8_t *data, size_t length)
{
    return call_radio_receive(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Validate the Zigbee driver container before stack activity begins. */
protocol_status_t zigbee_init(zigbee_driver_t *driver)
{
    return (driver != 0 && driver->name != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a Zigbee-related payload through the selected backend. */
int zigbee_send(zigbee_driver_t *driver, const uint8_t *data, size_t length)
{
    return call_radio_send(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Receive a Zigbee-related payload through the selected backend. */
int zigbee_receive(zigbee_driver_t *driver, uint8_t *data, size_t length)
{
    return call_radio_receive(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Validate the LoRa driver container before radio activity begins. */
protocol_status_t lora_init(lora_driver_t *driver)
{
    return (driver != 0 && driver->name != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Send a LoRa-related payload through the selected backend. */
int lora_send(lora_driver_t *driver, const uint8_t *data, size_t length)
{
    return call_radio_send(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Receive a LoRa-related payload through the selected backend. */
int lora_receive(lora_driver_t *driver, uint8_t *data, size_t length)
{
    return call_radio_receive(driver->ops, driver->backend, driver->context, driver->name, data, length);
}

/* Validate the Wi-Fi driver container before join or transport operations. */
protocol_status_t wifi_init(wifi_driver_t *driver)
{
    return (driver != 0) ? PROTOCOL_STATUS_OK : PROTOCOL_STATUS_ERROR;
}

/* Build a compact join command that carries SSID and security mode into the
 * selected backend. In real products this could map to an AT command, a vendor
 * SDK call, or another module-specific control path. */
int wifi_join(wifi_driver_t *driver)
{
    char join_buffer[128];
    size_t i = 0;
    const char prefix[] = "JOIN:";
    const char *ssid = driver->ssid != 0 ? driver->ssid : "ssid";
    const char *security = driver->security != 0 ? driver->security : "open";

    while (i < sizeof(prefix) - 1u) {
        join_buffer[i] = prefix[i];
        ++i;
    }
    while (*ssid != '\0' && i < sizeof(join_buffer) - 1u) {
        join_buffer[i++] = *ssid++;
    }
    if (i < sizeof(join_buffer) - 1u) {
        join_buffer[i++] = ',';
    }
    while (*security != '\0' && i < sizeof(join_buffer) - 1u) {
        join_buffer[i++] = *security++;
    }

    return call_socket_send(driver->ops, driver->backend, driver->context, "wifi://join",
                            (const uint8_t *)join_buffer, i);
}

/* Send application payload data after Wi-Fi association is established. */
int wifi_send(wifi_driver_t *driver, const char *endpoint, const uint8_t *data, size_t length)
{
    return call_socket_send(driver->ops, driver->backend, driver->context, endpoint, data, length);
}

/* Receive application payload data after Wi-Fi association is established. */
int wifi_receive(wifi_driver_t *driver, const char *endpoint, uint8_t *data, size_t length)
{
    return call_socket_receive(driver->ops, driver->backend, driver->context, endpoint, data, length);
}

/* Validate that MQTT has a transport beneath it and a broker URI above it. */
protocol_status_t mqtt_init(mqtt_driver_t *driver)
{
    return (driver != 0 && driver->transport != 0 && driver->broker_uri != 0) ? PROTOCOL_STATUS_OK
                                                                                : PROTOCOL_STATUS_ERROR;
}

/* Open the MQTT session by sending CONNECT through the transport and waiting
 * for a broker acknowledgment. */
int mqtt_connect(mqtt_driver_t *driver, const uint8_t *packet, size_t length, uint8_t *ack, size_t ack_length)
{
    if (ethernet_send(driver->transport, driver->broker_uri, packet, length) < 0) {
        return PROTOCOL_STATUS_ERROR;
    }
    return ethernet_receive(driver->transport, driver->broker_uri, ack, ack_length);
}

/* Publish one MQTT payload through the already established transport session. */
int mqtt_publish(mqtt_driver_t *driver, const uint8_t *packet, size_t length)
{
    return ethernet_send(driver->transport, driver->broker_uri, packet, length);
}
