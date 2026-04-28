# USB

## Standards Basis

USB behavior is defined by the `USB 2.0 Specification` from USB-IF, with newer families extending it. The base model includes host-centric bus management, descriptors, endpoints, transfer types, enumeration, and electrical requirements.

## Principle

USB is not a simple byte stream. It is a layered, host-controlled serial bus. A host initiates traffic, powers the bus, enumerates devices, and schedules transactions. Devices do not send arbitrary data whenever they want; they answer host requests or participate according to their configured endpoints and transfer type.

## Core Roles

- host: controls the bus and scheduling
- device: responds to host requests
- hub: expands the topology

The host sees each device through descriptors and configured endpoints.

## Enumeration

Enumeration is the standard startup sequence that turns a newly attached device into a known logical device.

Typical operation:

1. A device is attached and pull-up signaling reveals speed class.
2. The host resets the port.
3. The device responds on address `0`.
4. The host requests descriptors through control transfers on endpoint `0`.
5. The host assigns a unique USB address.
6. The host reads more descriptors such as configuration, interface, and endpoint descriptors.
7. The host selects a configuration.

Only after enumeration does the device become fully operational for its class functions.

## Endpoints And Pipes

USB communication is organized around endpoints. Endpoint `0` always exists for control transfers. Other endpoints are defined by the device descriptors.

Common transfer types:

- control
- bulk
- interrupt
- isochronous

Each serves a different scheduling and reliability purpose.

## Control Transfers

A standard control transfer consists of:

- setup stage
- optional data stage
- status stage

This is how standard requests such as `GET_DESCRIPTOR` or `SET_ADDRESS` operate.

## Where It Is Used

- virtual serial devices
- mass storage
- HID accessories
- firmware update ports
- cameras and peripherals

## Design And Bring-Up Notes

- Descriptor correctness is critical.
- Endpoint sizes and transfer types must match the intended class.
- Device-side firmware often needs interrupt-safe endpoint buffering.
- USB stack integration is usually more complex than UART, SPI, or I2C.

## Example Choices In This Repo

- `0x80` and `0x06` are used because they form a standard device-to-host `GET_DESCRIPTOR` setup request.
- Descriptor type `0x01` is used because the device descriptor is one of the first host queries during enumeration.
- Requested length `0x0012` is used because a USB 2.0 device descriptor is 18 bytes long.
- Endpoint `0` is used because control transfers always begin on endpoint zero.

## Repo Mapping

The repo models USB with `usb_driver_t`, `usb_ops_t`, `usb_init()`, and `usb_transfer()`. The example focuses on the control-transfer idea, but production USB support almost always relies on a vendor or RTOS USB stack. The comments in `src/usb_example.c` explain the setup packet fields and endpoint choice.
