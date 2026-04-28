# Protocol Examples

Public-repo-style C examples for common embedded and IoT communication protocols:

- UART
- SPI
- I2C
- CAN
- LIN
- Ethernet
- USB
- Modbus
- BLE
- Wi-Fi
- Zigbee
- LoRa
- MQTT

## Repository Goals

- explain what each protocol is and where it is used
- provide a reusable driver API for each protocol
- compile on PC with a mock backend
- stay portable to embedded targets through callback-based backends

## What This Repo Is

This project gives one small, buildable C example per protocol with a shared mock driver layer so the examples can compile on a desktop toolchain. The structure is meant to be useful for:

- firmware interview portfolios
- board bring-up starter repos
- hardware-software integration demos
- protocol API scaffolding before target-specific porting
- onboarding and interview prep

## What This Repo Is Not

These examples are not full production stacks. Real projects still need:

- target MCU SDK integration
- RTOS or scheduler integration where needed
- ISR/DMA handling
- PHY, transceiver, and radio drivers
- security hardening for network-facing protocols
- vendor SDK integration for MCU-specific peripherals and wireless stacks

## Documentation

- Driver model: `docs/plug-and-play-driver-model.md`
- Standards references: `docs/standards-references.md`
- Per-protocol notes: `docs/protocols/`

Each protocol document explains:

- the core principle
- common use cases
- embedded integration concerns
- how the repo models that protocol

## Build

```sh
make
```

Build one protocol:

```sh
make uart
make mqtt
make ble_pc
make ble_embedded
```

Run one example:

```sh
./build/uart_example
./build/mqtt_example
```

On Windows with MinGW:

```powershell
mingw32-make
.\build\uart_example.exe
```

## BLE Example Modes

The BLE sample supports two modes from the same source file:

- PC/demo mode: default build, uses the shared mock transport so the example is desktop-buildable.
- Embedded template mode: `make ble_embedded`, compiles the embedded code path with `BLE_PLATFORM_EMBEDDED` enabled.

The embedded path in `src/ble_example.c` is intentionally written as a vendor-neutral integration template. Replace the `ble_platform_*` functions with your SDK calls for Zephyr, ESP-IDF, STM32WB, nRF Connect SDK, or your in-house BLE stack.

## Layout

```text
protocol-examples/
|- Makefile
|- README.md
|- docs/
|  |- plug-and-play-driver-model.md
|  `- protocols/
|- include/
|  |- mock_drivers.h
|  |- protocol_common.h
|  `- protocol_drivers.h
`- src/
   |- mock_drivers.c
   |- protocol_drivers.c
   |- uart_example.c
   |- spi_example.c
   |- i2c_example.c
   |- can_example.c
   |- lin_example.c
   |- ethernet_example.c
   |- usb_example.c
   |- modbus_example.c
   |- ble_example.c
   |- wifi_example.c
   |- zigbee_example.c
   |- lora_example.c
   `- mqtt_example.c
```

## Porting Notes

Replace the mock layer in `src/mock_drivers.c` or plug in callback ops from your platform code:

- MCU HAL calls for UART/SPI/I2C/CAN/LIN
- MAC/PHY or socket layer for Ethernet
- USB device or host stack calls
- modem or radio SDK calls for BLE/Wi-Fi/Zigbee/LoRa
- TCP/TLS client plus broker library for MQTT

The examples intentionally keep protocol-facing logic separate from the hardware access layer to make board bring-up and schematic-driven integration easier.

## Driver API

The reusable protocol interfaces live in `include/protocol_drivers.h`.

- Use `PROTOCOL_BACKEND_MOCK` for desktop builds.
- Use `PROTOCOL_BACKEND_EMBEDDED` with callback ops for target hardware.
- Keep protocol logic in app code and keep board code in callback implementations.
