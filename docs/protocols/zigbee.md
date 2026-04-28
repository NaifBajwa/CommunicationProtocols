# Zigbee

## Standards Basis

Zigbee is maintained by the Connectivity Standards Alliance and is built on the `IEEE 802.15.4` PHY and MAC. The Zigbee specification adds network formation, routing, application objects, security, and interoperable cluster behavior above 802.15.4.

## Principle

Zigbee targets low-power, low-data-rate mesh networking. It is not only a radio link; it is a full stack with:

- IEEE 802.15.4 PHY and MAC
- Zigbee network layer
- Zigbee application support and cluster model

The stack is designed so products can join a mesh, route messages, and expose standardized application behaviors.

## Roles In A Zigbee Network

A Zigbee network usually includes:

- coordinator
- router
- end device

The coordinator forms the network. Routers extend the mesh. End devices are optimized for low power and may sleep extensively.

## Joining And Network Formation

Typical operation:

1. A coordinator forms a PAN.
2. Routers and end devices scan channels.
3. A joining device discovers a suitable parent.
4. The device associates and receives network parameters.
5. Security material and application discovery follow.

## Application Model

Zigbee uses:

- endpoints
- clusters
- profiles

Clusters define standardized application functions such as on/off control, measurement, or reporting. Devices exchange commands and attributes according to those cluster definitions.

## Routing And Delivery

Because Zigbee can form a mesh:

- traffic may traverse several routers
- parent-child relationships matter
- route discovery and neighbor knowledge influence reliability

This is one of the major differences from simpler star-only low-power links.

## Security

The Zigbee stack includes network-level security and key usage rules. Real products depend heavily on correct commissioning and key handling, not just packet transmission.

## Where It Is Used

- lighting
- sensors
- building automation
- smart energy products
- home automation

## Design And Bring-Up Notes

- Certification profiles and cluster interoperability matter more than just RF connectivity.
- Mesh topology and parent selection affect battery life and reliability.
- Many products use a certified vendor stack rather than writing Zigbee behavior from scratch.

## Example Choices In This Repo

- The payload bytes are intentionally profile-neutral so the sample is reusable across application domains.
- The example focuses on a cluster command because clusters are the core application mechanism in Zigbee.
- The acknowledgment buffer is small because many embedded confirmations are compact.

## Repo Mapping

The repo models Zigbee through `zigbee_driver_t` and a radio abstraction. That is intentionally simpler than the full stack, but the docs make clear that the real standard includes networking, routing, security, and application clusters above the radio. The comments in `src/zigbee_example.c` explain the profile-neutral cluster payload.
