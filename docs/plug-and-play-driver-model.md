# Plug-and-Play Driver Model

## Goal

This repository separates protocol logic from hardware access so the same example can be used in two ways:

- desktop compilation with the built-in mock backend
- embedded compilation with board-specific callbacks

## How It Works

Each protocol driver in `include/protocol_drivers.h` accepts:

- a `backend` selection
- optional callback operations for embedded targets
- an optional `context` pointer for board state, SDK handles, or RTOS objects

## Why This Is The Honest Version Of "Plug And Play"

No single generic C file can become a true production driver for every MCU, transceiver, USB controller, Wi-Fi chip, BLE stack, Ethernet MAC, or CAN controller. Those integrations always depend on:

- the silicon vendor SDK
- board clocks and pins
- DMA or interrupt model
- RTOS or bare-metal scheduling
- transceiver or module wiring

What this repo does provide is a plug-and-play application boundary:

- desktop examples run immediately using the mock backend
- embedded ports only need callback implementations instead of rewriting protocol logic

## Porting Pattern

1. Create a board file that owns the peripheral handles.
2. Implement the callback ops for the protocol you need.
3. Fill the `*_driver_t` struct with `PROTOCOL_BACKEND_EMBEDDED`.
4. Pass your callback table and context pointer into the driver.
5. Reuse the example or application logic unchanged.

## Example Sketch

```c
static int board_uart_send(void *context, const uint8_t *data, size_t length)
{
    board_uart_t *uart = (board_uart_t *)context;
    return vendor_uart_tx(uart->instance, data, length);
}

static int board_uart_receive(void *context, uint8_t *data, size_t length)
{
    board_uart_t *uart = (board_uart_t *)context;
    return vendor_uart_rx(uart->instance, data, length);
}

static const uart_ops_t board_uart_ops = {
    board_uart_send,
    board_uart_receive
};

uart_driver_t uart = {
    115200u,
    PROTOCOL_BACKEND_EMBEDDED,
    &board_uart_ops,
    &board_uart_context
};
```

## Current Scope

The repo includes:

- reusable driver APIs for all listed protocols
- a working mock backend
- composition for layered protocols like Modbus and MQTT
- vendor-neutral embedded hook points

It does not include vendor SDK code because that would make the repo board-specific rather than reusable.
