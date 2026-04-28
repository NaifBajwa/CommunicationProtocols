# CAN

## Standards Basis

Classic CAN and CAN FD are standardized in the `ISO 11898` family. In practical embedded work, `ISO 11898-1` defines the data-link behavior and `ISO 11898-2` defines the common high-speed physical layer.

## Principle

CAN is a multi-master message bus designed for deterministic behavior in electrically noisy systems. Nodes broadcast frames identified by message identifier rather than destination address. All nodes see the bus and decide locally whether to accept a frame.

## Physical And Signaling Model

CAN commonly uses a differential pair:

- `CAN_H`
- `CAN_L`

The physical layer uses dominant and recessive signaling:

- dominant bits override recessive bits
- recessive bits represent the idle state

This property is what makes CAN arbitration nondestructive.

## How A CAN Frame Works

In classic CAN, a data frame typically contains:

- start of frame
- arbitration field with identifier and RTR information
- control field
- data field
- CRC field
- acknowledge field
- end of frame

Classic CAN payload is up to 8 bytes. CAN FD extends the payload and data-rate behavior.

## Arbitration

When multiple nodes start transmitting together:

1. Each node transmits its identifier bit by bit.
2. While transmitting, each node also monitors the bus.
3. If a node sends recessive but reads dominant, it stops transmitting.
4. The frame with the numerically lowest identifier wins access because dominant bits override recessive bits earlier in the identifier field.

This yields deterministic priority without collisions destroying the winning frame.

## Acknowledge And Error Handling

Every receiver that validates the frame can drive the ACK slot dominant. CAN also includes strong error handling:

- bit monitoring
- bit stuffing checks
- CRC validation
- frame format checks
- acknowledge checking

Nodes maintain transmit and receive error counters and can move through states such as:

- error active
- error passive
- bus off

## Where It Is Used

- automotive ECUs
- battery systems
- industrial machines
- robotics
- off-highway equipment

## Design And Bring-Up Notes

- Bit timing must match the network.
- Proper termination is mandatory.
- Common-mode and grounding problems often show up as intermittent faults.
- Acceptance filters and interrupt rates matter for CPU load.

## Example Choices In This Repo

- `500 kbit/s` is used because it is one of the most common classic CAN bit rates.
- Identifier `0x123` is used as a realistic standard frame ID without tying the sample to one proprietary network map.
- The receive buffer is `8` bytes because that is the classic CAN maximum payload size.

## Repo Mapping

The repo models CAN with `can_driver_t`, `can_ops_t`, `can_init()`, `can_send_frame()`, and `can_receive_frame()`. Embedded ports should connect those callbacks to the MCU CAN or FDCAN controller driver and its filter configuration. The comments in `src/can_example.c` explain the chosen bit rate, ID, and payload sizing.
