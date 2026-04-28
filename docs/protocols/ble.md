# BLE

## Standards Basis

BLE is defined by the Bluetooth Core Specification maintained by the Bluetooth SIG. The standard covers the controller, the host, GAP procedures, GATT services, ATT operations, security, advertising, scanning, initiating, and connected data exchange.

## Principle

BLE is a low-power wireless system designed around short packets, efficient duty cycling, and role-based procedures. A BLE product usually contains:

- controller: radio, PHY, link layer
- host: higher layers such as L2CAP, ATT, GATT, GAP, and security manager

The standard separates discovery, connection management, attribute transport, and application data modeling.

## Device Discovery

Discovery begins with advertising and scanning.

Operation sequence:

1. An advertiser periodically transmits advertising packets on designated channels.
2. A scanner listens for those packets.
3. Depending on the advertising type, the scanner may send a scan request.
4. The advertiser may answer with a scan response.

Advertising payloads are structured as advertising data elements rather than arbitrary raw bytes.

## Connection Establishment

If a central wants a connection:

1. The central listens for advertising.
2. The central sends a connection request.
3. The two devices move from advertising channels to data channels.
4. Connection timing is defined by parameters such as interval, latency, and supervision timeout.

## ATT And GATT

BLE application data is usually not exchanged as free-form byte streams. Instead:

- ATT defines attribute operations such as read, write, notify, and indicate
- GATT organizes attributes into services and characteristics

Common GATT operations:

- read characteristic value
- write characteristic value
- receive notifications from a server
- receive indications with acknowledgment

## Security

The standard defines pairing and bonding procedures. Depending on capabilities, devices may use:

- Just Works
- passkey entry
- numeric comparison
- out-of-band methods

Security establishes keys used for encryption and integrity.

## Roles

BLE roles commonly include:

- broadcaster
- observer
- peripheral
- central

These roles describe behavior during discovery and connection procedures.

## Peripheral Versus Central Behavior

In most product code, the practical split is:

- peripheral usually behaves as the GATT server
- central usually behaves as the GATT client

That is not an absolute law of physics, but it is the dominant product pattern.

### Peripheral And GATT Server Flow

When the device is implemented as a peripheral:

1. It builds a local GATT database with services, characteristics, and descriptors.
2. It configures advertising data and optional scan response data.
3. It enters the advertising state.
4. It accepts an incoming connection request from a central.
5. It answers ATT requests against its local attribute table.
6. If a client enables notifications or indications, it can push value changes asynchronously.

Typical firmware responsibilities in this role:

- create service and characteristic table
- own characteristic storage
- validate incoming writes
- send notifications when the application state changes
- tune advertising interval for power and discovery latency

### Central And GATT Client Flow

When the device is implemented as a central:

1. It starts scanning.
2. It filters scan results by address, name, UUID, or manufacturer data.
3. It initiates a connection to the chosen peripheral.
4. It performs service and characteristic discovery.
5. It reads values, writes values, and subscribes to notifications.
6. It reacts to connection parameter updates, disconnects, and reconnects.

Typical firmware responsibilities in this role:

- maintain discovery policy
- choose which peer to connect to
- cache discovered handles if desired
- manage subscribe and unsubscribe behavior
- handle reconnect and timeout logic

## Server And Client Operations

At ATT and GATT level, a server commonly supports:

- characteristic read
- characteristic write
- notifications
- indications

A client commonly performs:

- service discovery
- characteristic discovery
- descriptor discovery when needed
- read requests
- write requests or commands
- CCCD writes to enable notifications or indications

## Repo Mapping

The BLE example in `src/ble_example.c` now demonstrates both sides:

- a peripheral plus GATT server flow that advertises, accepts a connection, processes a write, and sends a notification
- a central plus GATT client flow that scans, connects, discovers a service, reads a characteristic, writes a characteristic, and subscribes to notifications

## Where It Is Used

- wearables
- phone provisioning
- medical accessories
- beacons
- battery-powered sensors

## Design And Bring-Up Notes

- Most embedded teams integrate a vendor BLE stack rather than implementing the Core Spec from scratch.
- Connection parameters and advertising intervals directly affect power and responsiveness.
- GATT schema design is often the most important application-level decision.

## Repo Mapping

The repo models BLE with `ble_driver_t` and keeps the example split between desktop mock behavior and embedded hook points. That reflects the real standard layering, where application logic sits above a vendor stack rather than above raw radio control.
