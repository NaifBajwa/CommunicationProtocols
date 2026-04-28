# Ethernet

## Standards Basis

Ethernet is standardized in the `IEEE 802.3` family. The standard defines MAC behavior, frame format, and multiple physical layers over copper and fiber.

## Principle

Ethernet moves frames between devices on a local network. In embedded systems it often serves as the data-link and physical foundation below IP, TCP, UDP, HTTP, MQTT, or industrial protocols.

## How Ethernet Frames Work

An Ethernet frame contains, conceptually:

- destination MAC address
- source MAC address
- length or EtherType
- payload
- frame check sequence

The MAC address identifies the network interface rather than the application endpoint.

## Layering

In modern embedded devices, the flow usually looks like:

1. application creates payload
2. transport layer such as TCP or UDP encapsulates it
3. IP layer adds network addressing
4. Ethernet MAC wraps the packet in an Ethernet frame
5. PHY transmits symbols on the cable

The MAC handles frame-level transmission. The PHY handles electrical or optical encoding.

## Switching And Delivery

Most Ethernet systems today are switched:

- a switch learns MAC addresses on ports
- frames are forwarded only where needed
- collisions of the old shared-medium model are no longer the normal case

## Operational Details

- Broadcast and multicast frames are possible.
- Full-duplex point-to-point links dominate modern systems.
- Auto-negotiation commonly chooses speed and duplex.
- CRC in the frame check sequence detects corruption on the link.

## Where It Is Used

- PLCs
- industrial gateways
- cameras
- edge servers
- factory controllers

## Design And Bring-Up Notes

- Embedded bring-up usually includes PHY reset, MDIO configuration, link detection, and MAC descriptor setup.
- IP networking is separate from Ethernet framing and usually handled by a stack such as lwIP.
- Cable quality, magnetics, grounding, and EMI layout matter.

## Example Choices In This Repo

- A small HTTP `GET /health` request is used because health endpoints are common embedded diagnostics.
- `192.168.1.50` is used as a recognizable private-lan address.
- TCP port `80` is used because it is the standard port for plain HTTP.

## Repo Mapping

The repo models Ethernet as a transport abstraction with `ethernet_driver_t`, `socket_ops_t`, `ethernet_init()`, `ethernet_send()`, and `ethernet_receive()`. On real hardware, the callbacks normally connect to a TCP/IP stack rather than a raw frame API. The comments in `src/ethernet_example.c` explain the HTTP probe and endpoint values.
