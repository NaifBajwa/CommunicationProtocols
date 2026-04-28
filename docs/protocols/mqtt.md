# MQTT

## Standards Basis

MQTT is standardized by OASIS. The current major standard is `MQTT Version 5.0`, which defines control packets, session behavior, topic-based publish-subscribe messaging, quality-of-service rules, retained messages, keep alive, and error reporting.

## Principle

MQTT is a broker-based publish-subscribe protocol. Clients do not send data directly to one another. Instead:

- publishers send messages to a broker on topics
- subscribers express interest in topics
- the broker distributes matching messages

This decouples producers and consumers in space, time, and implementation.

## How A Session Starts

Typical operation:

1. Client opens a transport connection, usually TCP.
2. Client sends `CONNECT`.
3. Broker replies with `CONNACK`.
4. Client may send `SUBSCRIBE`, `PUBLISH`, `PINGREQ`, and other control packets.
5. Session ends with `DISCONNECT` or transport closure.

## Control Packets

The standard defines packet types such as:

- `CONNECT`
- `CONNACK`
- `PUBLISH`
- `PUBACK`
- `SUBSCRIBE`
- `SUBACK`
- `PINGREQ`
- `PINGRESP`
- `DISCONNECT`

These are not arbitrary strings; they are binary control packets with a defined header and field structure.

## Topics And Subscriptions

An MQTT topic is a hierarchical string. A publisher writes to a topic. A subscriber registers a topic filter. The broker matches publications to subscriptions.

This means:

- publisher and subscriber do not need direct knowledge of each other
- one publisher can feed many subscribers
- one subscriber can receive from many publishers

## Quality Of Service

MQTT defines three QoS levels:

- QoS 0: at most once
- QoS 1: at least once
- QoS 2: exactly once

Higher QoS adds state and handshake complexity.

## Session Features

Important operational concepts include:

- keep alive
- retained messages
- clean start or session persistence
- will message
- reason codes and properties in MQTT 5.0

These make MQTT far more than a simple telemetry packet format.

## Where It Is Used

- cloud telemetry
- command and control
- gateway-to-cloud integration
- fleet monitoring
- building and industrial IoT

## Design And Bring-Up Notes

- TLS is common in production.
- Topic design, reconnect logic, and offline buffering are major architectural choices.
- MQTT is an application protocol and depends entirely on an underlying transport such as Ethernet, Wi-Fi, or cellular.

## Example Choices In This Repo

- Protocol level `0x04` is used in the CONNECT packet because it corresponds to MQTT 3.1.1, which is widely supported.
- Keep alive `0x003C` is used for a 60-second interval, a common demo-friendly value.
- Broker port `1883` is used because it is the standard non-TLS MQTT port.
- Topic `factory/temp` and payload `25.4C` are used to make the sample read like straightforward telemetry.

## Repo Mapping

The repo models MQTT with `mqtt_driver_t`, `mqtt_init()`, `mqtt_connect()`, and `mqtt_publish()`, layered on top of `ethernet_driver_t`. That mirrors the standard layering where MQTT sits above a reliable transport. The comments in `src/mqtt_example.c` explain the CONNECT and PUBLISH field choices.
