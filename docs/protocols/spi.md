# SPI

## Standards Context

SPI is a de facto serial bus convention originally popularized by Motorola rather than a single open multi-vendor standards document like I2C or USB. In practice, embedded systems rely on the widely adopted four-signal master-peripheral model and its standard timing concepts such as clock polarity and clock phase.

## Principle

SPI is a synchronous serial bus. One controller provides a clock and selects one peripheral at a time. A typical SPI link uses:

- `SCLK` for serial clock
- `MOSI` for controller-to-peripheral data
- `MISO` for peripheral-to-controller data
- `CS` or `SS` for chip select

Unlike UART, SPI is clocked. Unlike I2C, it does not use addressing on the wire. The selected peripheral is determined by the chip-select line.

## How An SPI Transfer Works

Operation sequence:

1. The controller asserts chip select for the target peripheral.
2. The controller generates clock pulses on `SCLK`.
3. On each clock cycle, one bit is shifted out on `MOSI` and one bit is sampled on `MISO`.
4. After the required number of bits, the controller deasserts chip select.

SPI is naturally full-duplex because shifting occurs in both directions at the same time.

## Clock Modes

SPI timing is described by:

- `CPOL`: idle level of the clock
- `CPHA`: which edge samples data and which edge shifts data

These two parameters create the four standard SPI modes:

- Mode 0: `CPOL=0`, `CPHA=0`
- Mode 1: `CPOL=0`, `CPHA=1`
- Mode 2: `CPOL=1`, `CPHA=0`
- Mode 3: `CPOL=1`, `CPHA=1`

The controller and peripheral must use the same mode.

## Operational Details

- Frame sizes vary by controller, often 8 or 16 bits.
- There is no built-in acknowledge or retry mechanism.
- There is no standard discovery or enumeration mechanism.
- Many peripherals define command byte plus address plus payload conventions on top of SPI.
- Multi-peripheral systems often share `SCLK`, `MOSI`, and `MISO` while using separate chip selects.

## Where It Is Used

- NOR flash
- displays
- ADCs and DACs
- inertial sensors
- radio chips

## Design And Bring-Up Notes

- Verify clock mode first.
- Check whether data is MSB-first or LSB-first.
- Watch maximum clock rate, setup time, hold time, and chip-select timing.
- Long traces, high clock rates, and multiple loads may require signal-integrity tuning.

## Example Choices In This Repo

- `0x9F` is used because it is the standard JEDEC Read ID command on many SPI flash devices.
- `1 MHz` is used as a conservative first-pass SPI clock for bring-up.
- The trailing `0x00` bytes are used to generate clocks while the flash shifts ID bytes back.

## Repo Mapping

The repo models SPI with `spi_driver_t`, `spi_ops_t`, `spi_init()`, and `spi_transfer()`. Embedded targets should map the transfer callback to the MCU SPI peripheral or a board support package that handles chip select externally. The comments in `src/spi_example.c` explain the JEDEC command and clock choice.
