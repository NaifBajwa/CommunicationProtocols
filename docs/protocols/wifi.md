# Wi-Fi

## Standards Basis

Wi-Fi products are built on the `IEEE 802.11` family of MAC and PHY standards. Certification and interoperability profiles are driven by the Wi-Fi Alliance, while the underlying WLAN technical standard is maintained by the IEEE 802.11 working group.

## Principle

Wi-Fi is a wireless LAN technology. At the standard level it defines MAC and PHY behavior for wireless local networking. In embedded systems it usually acts as the link below IP networking, application sockets, web APIs, or cloud protocols.

## How A Basic Wi-Fi Join Works

In infrastructure mode, a station joins an access point through a standard sequence:

1. The station scans for networks, either passively or actively.
2. The station discovers candidate BSSIDs and SSIDs from beacon or probe response frames.
3. The station authenticates using the selected security scheme.
4. The station associates with the access point.
5. Upper-layer configuration such as DHCP typically follows.

The exact security handshake depends on the security mode, but the MAC-level concepts of scanning, authentication, and association are fundamental.

## MAC Operation

IEEE 802.11 is not simply Ethernet over radio. It has its own medium-access behavior. A central concept is carrier sense with collision avoidance:

- listen before transmit
- random backoff
- acknowledgment of received frames

Because devices cannot reliably detect collisions in the same way wired Ethernet once did, avoidance and retry behavior are central to the standard.

## Frame Types

802.11 defines several major frame classes:

- management frames
- control frames
- data frames

Management frames are used for discovery and association. Control frames support reliability and channel access. Data frames carry higher-layer traffic.

## Security

Real deployments typically use modern WPA-family security on top of the 802.11 link. From a system perspective, Wi-Fi integration often combines:

- 802.11 MAC and PHY
- security and key management
- IP stack
- socket interface

## Where It Is Used

- consumer IoT
- cameras
- edge appliances
- smart-home gateways
- OTA-capable products

## Design And Bring-Up Notes

- Antenna design, calibration, and regulatory domain configuration matter.
- Join latency can dominate startup time.
- Power-save behavior must match the product duty cycle.
- Many embedded products integrate through a module or vendor SDK rather than a raw 802.11 MAC driver.

## Example Choices In This Repo

- SSID `Lab_AP` is used as a neutral bench-network name that reads clearly in logs.
- Security mode `WPA2` is used because it is a very common deployment baseline.
- The example focuses on join flow first because association is often the first major milestone in Wi-Fi bring-up.

## Repo Mapping

The repo models Wi-Fi with `wifi_driver_t`, `wifi_join()`, `wifi_send()`, and `wifi_receive()`. This abstracts the standard join flow and transport behavior behind a portable interface. The comments in `src/wifi_example.c` explain the SSID, security mode, and buffer choices.
