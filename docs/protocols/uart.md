# UART

## Standards Context

UART is best understood as a hardware framing method rather than a single end-to-end protocol standard. The UART block defines how bytes are serialized into a start bit, data bits, optional parity, and stop bits. The electrical layer is often defined separately by standards such as EIA/TIA-232, EIA/TIA-485, or board-level CMOS or TTL signaling.

## Principle

UART is asynchronous. The transmitter and receiver do not share a clock line. Instead, both sides agree ahead of time on:

- baud rate
- number of data bits
- parity mode
- number of stop bits
- idle polarity

The line is normally idle-high in the common logic convention. A frame begins with a start bit driven low. The receiver detects that edge, waits into the bit period, and then samples each bit at the configured baud rate.

## How A UART Frame Works

The common `8N1` format means:

- `1` start bit
- `8` data bits
- `N` for no parity
- `1` stop bit

Operation sequence:

1. The line stays idle high.
2. The transmitter drives a start bit low for one bit time.
3. The transmitter shifts out the data bits, usually least-significant bit first.
4. If parity is enabled, one parity bit follows the data bits.
5. One or more stop bits return the line to logic high.

The receiver usually oversamples the line to tolerate small clock mismatch and noise. Common implementations use 8x or 16x oversampling.

## Operational Details

- There is no addressing in raw UART.
- There is no arbitration.
- Flow control is optional and can be software based (`XON/XOFF`) or hardware based (`RTS/CTS`).
- Error detection is minimal unless the higher-level protocol adds CRC or checksum bytes.
- Typical receiver status includes framing error, parity error, noise error, and overrun error.

## Where It Is Used

- debug console ports
- AT-command modules
- bootloaders
- GPS and GNSS receivers
- RS-485 multidrop networks when combined with a transceiver and higher-level protocol

## Design And Bring-Up Notes

- Both ends must use matching baud and frame format.
- Clock accuracy matters more at higher baud rates.
- Long cables usually require an electrical standard such as RS-232 or RS-485 instead of direct MCU pins.
- DMA and interrupt-driven receive paths are common in embedded firmware.

## Example Choices In This Repo

- `115200` baud is used because it is one of the most common debug-console and module defaults.
- `AT+GMR` is used because it is a familiar firmware-identification command in AT-style devices.
- The command ends with `\r\n` because many command interpreters expect carriage return plus line feed.

## Repo Mapping

The repo models UART with `uart_driver_t`, `uart_ops_t`, `uart_init()`, `uart_write()`, and `uart_read()`. The desktop backend uses the mock transport. Embedded ports should connect the callbacks to the MCU HAL, DMA layer, or RTOS serial driver. The comments in `src/uart_example.c` explain the chosen baud rate, command, and buffer sizes.
