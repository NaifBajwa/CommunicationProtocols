# LoRa

## Standards Basis

The term `LoRa` refers to the physical radio modulation. The open network protocol most teams mean in product work is `LoRaWAN`, maintained by the LoRa Alliance. The LoRaWAN specification defines end-device classes, message structure, security model, and network architecture above the LoRa physical layer.

## Principle

LoRaWAN is built for long range, low power, and small payloads. The architecture is not mesh. It is a star-of-stars model:

- end devices transmit over LoRa radio
- one or more gateways receive the same uplink
- gateways forward packets over IP
- a network server manages the link

## Device Classes

The standard defines three main end-device classes:

- Class A
- Class B
- Class C

Class A is mandatory and lowest power. After each uplink it opens two short receive windows for downlink. Class B adds scheduled receive opportunities. Class C keeps the receive window open much more often and is suited to externally powered devices.

## How A Basic Exchange Works

For the required Class A behavior:

1. The device transmits an uplink when its application chooses.
2. The network may answer in receive window 1 or receive window 2.
3. If there is no downlink, the device can return to low power until the next uplink.

This is a key part of how the standard achieves long battery life.

## Security And Activation

LoRaWAN uses layered security with session keys. Devices are commonly activated using:

- OTAA: Over-The-Air Activation
- ABP: Activation By Personalization

Modern deployments usually prefer OTAA because it supports better key lifecycle management.

## Data Rate And ADR

The network can manage data rate and power through Adaptive Data Rate:

- lower data rate improves range
- higher data rate reduces airtime

That tradeoff is fundamental to the standard.

## Where It Is Used

- metering
- agriculture
- remote telemetry
- environmental monitoring
- logistics and asset tracking

## Design And Bring-Up Notes

- Regional parameters matter; frequencies and channel plans differ by region.
- Time-on-air and duty-cycle constraints shape application design.
- Many systems use certified modules and existing LoRaWAN stacks rather than implementing the link from scratch.

## Example Choices In This Repo

- The uplink is deliberately short because airtime efficiency matters in low-power long-range systems.
- The leading bytes act like simple application metadata while the trailing bytes make the payload easy to recognize in logs.
- The small downlink buffer reflects the fact that many LoRaWAN downlinks are compact command or acknowledgment messages.

## Repo Mapping

The repo uses `lora_driver_t` as a portable radio abstraction. The doc clarifies that a production LoRa product is usually really a LoRaWAN product, with network-server interaction and class behavior above the RF link. The comments in `src/lora_example.c` explain the short payload and downlink buffer choices.
