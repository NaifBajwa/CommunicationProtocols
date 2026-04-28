# LIN

## Standards Basis

LIN is defined by the `LIN Specification Package Revision 2.2A`. It standardizes the physical layer, frame structure, scheduling model, transport layer, diagnostics, and configuration description.

## Principle

LIN is a low-cost serial network used where CAN would be unnecessary. It is built around one master and one or more slaves. The master controls timing by publishing a schedule table. Slaves only respond when the schedule tells them to.

## Bus Model

LIN usually uses:

- one single-wire bus
- one master
- multiple slaves
- a UART-like physical signaling model adapted to LIN timing rules

Because it is schedule based, LIN trades bandwidth and flexibility for simplicity and low implementation cost.

## How A LIN Frame Works

A LIN frame contains:

- `break`
- `sync`
- `identifier`
- `response`

Operation sequence:

1. The master sends a `break` field to mark the start of a frame.
2. The master sends a fixed `sync` byte, typically `0x55`, so slaves can align timing.
3. The master sends the protected identifier.
4. Depending on the frame type, either the master or one slave sends the response bytes.
5. The response ends with a checksum.

## Protected Identifier

The identifier includes:

- 6 identifier bits
- 2 parity bits

The parity bits help detect header corruption.

## Response And Checksum

The response typically includes:

- 1 to 8 data bytes
- checksum byte

Two checksum models exist in the LIN family:

- classic checksum
- enhanced checksum

## Schedule-Based Operation

The master periodically sends headers according to a schedule table. That means:

- network timing is deterministic
- no arbitration is needed
- sleep and wakeup behavior are easier to manage

Diagnostics and sporadic or event-triggered frames also exist, but the schedule remains the organizing structure.

## Where It Is Used

- mirrors
- door modules
- seat control
- HVAC panels
- simple body electronics

## Design And Bring-Up Notes

- LIN timing depends on stable baud configuration and proper break generation.
- Slave response latency must fit the schedule.
- The schedule table is often as important as the low-level driver.

## Example Choices In This Repo

- `19200` baud is used because it is a common LIN network speed.
- `0x55` appears in the sample payload because it is the well-known LIN sync byte.
- Identifier `0x12` is a neutral demo protected ID chosen to look like a normal scheduled frame.

## Repo Mapping

The repo models LIN with `lin_driver_t`, `lin_ops_t`, `lin_init()`, and `lin_publish_frame()`. Embedded ports typically bind the callback to a UART or LIN-capable peripheral plus schedule management code in the application layer. The comments in `src/lin_example.c` explain the baud rate, ID, and sync-oriented demo bytes.
