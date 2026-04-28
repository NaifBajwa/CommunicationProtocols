# Standards References

This file lists the main standards or authoritative specification pages used to shape the protocol documentation in this repository.

## Protocol References

- UART: UART framing is a hardware interface model rather than a single universal end-to-end standard. In practice it is commonly paired with physical-layer standards such as EIA/TIA-232 and EIA/TIA-485, or with board-level CMOS or TTL signaling.
- SPI: SPI is a de facto interface model rather than a single universal open multi-vendor standard. The docs follow the widely adopted Motorola-style SPI timing model with CPOL and CPHA behavior.
- I2C: NXP `UM10204 I2C-bus specification and user manual`
- CAN: `ISO 11898` family, especially `ISO 11898-1` and `ISO 11898-2`
- LIN: `LIN Specification Package Revision 2.2A`
- Ethernet: `IEEE 802.3`
- USB: `USB 2.0 Specification` from USB-IF
- Modbus: `Modbus Application Protocol Specification V1.1b3` and `Modbus Serial Line Protocol and Implementation Guide V1.02`
- BLE: Bluetooth SIG `Bluetooth Core Specification`
- Wi-Fi: `IEEE 802.11` family
- Zigbee: Connectivity Standards Alliance Zigbee specification built on `IEEE 802.15.4`
- LoRa: LoRa Alliance `LoRaWAN` specification above the LoRa physical layer
- MQTT: OASIS `MQTT Version 5.0`

## Notes

- Some of these standards are paywalled or controlled by a standards body even when public overview pages are easier to access than the base specification itself.
- For `UART` and `SPI`, the repo docs intentionally explain the de facto framing and timing conventions because there is no single modern open protocol standard that plays the same role as the formal specs used by protocols like I2C, USB, BLE, or MQTT.
