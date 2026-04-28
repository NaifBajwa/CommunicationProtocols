# Modbus

## Standards Basis

Modbus is defined by the `Modbus Application Protocol Specification V1.1b3`. For serial links, the `Modbus Serial Line Protocol and Implementation Guide V1.02` is also important. Modbus is an application-layer protocol and can run over different transports such as serial links and TCP/IP.

## Principle

Modbus uses a request-reply model. A client asks for data or requests an action. A server responds with data, confirmation, or an exception. The protocol organizes device data into coils, discrete inputs, input registers, and holding registers.

## Data Model

The classic logical object types are:

- coils: single-bit read/write
- discrete inputs: single-bit read-only
- input registers: 16-bit read-only
- holding registers: 16-bit read/write

The application protocol defines how function codes operate on these logical objects.

## Protocol Data Unit

The Modbus PDU contains:

- function code
- function-specific data

The transport wraps the PDU into an ADU.

Examples:

- Modbus RTU adds server address and CRC
- Modbus TCP adds the MBAP header and omits the RTU CRC

## Common Operation Sequence

A standard read transaction looks like this conceptually:

1. Client sends function code such as `0x03` for Read Holding Registers.
2. Request data identifies starting address and quantity.
3. Server validates the request.
4. Server returns the function code plus byte count and register data.

If an error occurs, the server returns an exception response with the function code ORed with `0x80` and an exception code.

## Function Codes

Important standard function codes include:

- `0x01` Read Coils
- `0x02` Read Discrete Inputs
- `0x03` Read Holding Registers
- `0x04` Read Input Registers
- `0x05` Write Single Coil
- `0x06` Write Single Register
- `0x0F` Write Multiple Coils
- `0x10` Write Multiple Registers

## Modbus RTU Operation

In Modbus RTU:

- frames are binary encoded
- the serial line is usually half duplex on RS-485
- timing gaps are part of frame delimiting
- CRC protects the frame

The link discipline matters as much as the function code handling.

## Modbus TCP Operation

In Modbus TCP:

- TCP provides the byte stream
- the MBAP header carries transaction and unit information
- the server typically listens on TCP port `502`

The application PDU remains recognizable even though the transport is different.

## Where It Is Used

- PLCs
- drives
- meters
- HVAC controllers
- industrial gateways

## Design And Bring-Up Notes

- Address mapping in vendor manuals is often confusing because documentation may use 1-based register labels while the protocol uses zero-based addressing in the message fields.
- For RTU, CRC and inter-frame timing must be correct.
- For RS-485, transceiver direction control is usually part of the driver.

## Example Choices In This Repo

- Slave address `0x01` is used because it is the most familiar Modbus lab and tutorial address.
- Function code `0x03` is used because Read Holding Registers is a standard first integration test.
- Starting address `0x0010` and quantity `0x0002` keep the sample compact while still showing a multi-register read.
- `19200` baud is used because it is a common Modbus RTU serial setting.

## Repo Mapping

The repo models Modbus as a layered driver with `modbus_driver_t` above `uart_driver_t`. That matches the standard architecture: Modbus is the application protocol, while UART or TCP is only the transport. The comments in `src/modbus_example.c` explain the request fields and serial settings.
