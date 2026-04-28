# I2C

## Standards Basis

I2C is defined by NXP's `UM10204 I2C-bus specification and user manual`. The spec defines the two-wire bus, timing, electrical behavior, addressing, arbitration, acknowledge handling, and speed modes.

## Principle

I2C is a synchronous two-wire bus with:

- `SCL` for clock
- `SDA` for data

Both lines are open-drain or open-collector and require pull-up resistors. Devices pull the line low actively and let the resistor return it high. This enables multiple devices to share the bus safely.

## How Transfers Work

An I2C transaction is framed by bus conditions rather than dedicated chip-select wires.

Operation sequence:

1. The controller creates a `START` condition by pulling `SDA` low while `SCL` is high.
2. The controller sends the target address plus the read or write bit.
3. The receiver responds with `ACK` by driving the next acknowledge bit low.
4. Data bytes follow, eight bits at a time, with one acknowledge bit after each byte.
5. The controller ends the transaction with a `STOP` condition by releasing `SDA` high while `SCL` is high.

## Addressing

The standard supports:

- 7-bit addressing
- 10-bit addressing

In most embedded systems, 7-bit addressing is the common case.

## Read And Write Patterns

Common write transaction:

1. `START`
2. address + write bit
3. register address or command byte
4. one or more data bytes
5. `STOP`

Common register read transaction:

1. `START`
2. address + write bit
3. register address
4. repeated `START`
5. address + read bit
6. one or more data bytes
7. controller sends `NACK` after the final byte
8. `STOP`

The repeated `START` lets the controller change direction without releasing the bus.

## Arbitration And Clock Stretching

Because the lines are wired-AND:

- multiple controllers can attempt to start at once
- arbitration is resolved nondestructively
- a device that transmits a high but observes a low has lost arbitration

The spec also allows clock stretching, where a target holds `SCL` low to delay the next bit until it is ready.

## Speed Modes

The standard defines several speed classes including:

- Standard-mode at 100 kbit/s
- Fast-mode at 400 kbit/s
- Fast-mode Plus at 1 Mbit/s
- High-speed mode at 3.4 Mbit/s

## Where It Is Used

- sensors
- PMICs
- RTCs
- EEPROMs
- GPIO expanders

## Design And Bring-Up Notes

- Pull-up value and bus capacitance are critical.
- Address conflicts can prevent a clean design.
- Some devices stretch the clock and some controllers handle that poorly.
- Logic analyzers are extremely useful for seeing `START`, `ACK`, repeated `START`, and `STOP`.

## Example Choices In This Repo

- Address `0x68` is used because it is a very common 7-bit address for sensor-style devices.
- Register `0x0F` is used because many devices place an identification register there.
- `400 kHz` is used because it represents I2C Fast-mode, a common real product setting.

## Repo Mapping

The repo models I2C with `i2c_driver_t`, `i2c_ops_t`, `i2c_init()`, and `i2c_write_read()`. Embedded ports should map the callback to the vendor I2C transfer API, including repeated-start support if needed. The comments in `src/i2c_example.c` explain the address, register, and speed choices.
