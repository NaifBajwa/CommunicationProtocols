#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate the two MQTT actions most teams need first: CONNECT and PUBLISH. */
int main(void)
{
    /* This packet is a compact MQTT 3.1.1 CONNECT message:
     * - 0x10 fixed header for CONNECT
     * - protocol name "MQTT"
     * - level 0x04 for MQTT 3.1.1
     * - flags 0x02 for clean session
     * - keep alive 0x003C for 60 seconds
     * - client ID "edge-node1"
     * It is hand-built here so readers can see the actual wire-level fields. */
    const uint8_t connect_packet[] = {
        0x10, 0x16, 0x00, 0x04, 'M', 'Q', 'T', 'T',
        0x04, 0x02, 0x00, 0x3C, 0x00, 0x0A, 'e', 'd',
        'g', 'e', '-', 'n', 'o', 'd', 'e', '1'
    };

    /* This packet is a simple QoS 0 PUBLISH frame for topic "factory/temp"
     * carrying the payload "25.4C", which fits the sensor-oriented theme used
     * elsewhere in the repo. */
    const uint8_t publish_packet[] = {
        0x30, 0x17, 0x00, 0x0B, 'f', 'a', 'c', 't', 'o', 'r', 'y', '/',
        't', 'e', 'm', 'p', '2', '5', '.', '4', 'C'
    };

    /* Eight bytes is plenty for a compact CONNACK-style mock reply. */
    uint8_t broker_reply[8] = { 0 };
    ethernet_driver_t ethernet = { PROTOCOL_BACKEND_MOCK, 0, 0 };

    /* Port 1883 is the standard non-TLS MQTT broker port, and "edge-node1" is
     * a readable demo client ID that fits the industrial telemetry scenario. */
    mqtt_driver_t mqtt = { &ethernet, "mqtt://broker.local:1883", "edge-node1" };

    protocol_banner("MQTT");
    /* MQTT sits above a network transport, so the driver reuses the Ethernet abstraction. */
    protocol_step("Connect to a broker and publish a telemetry payload.");
    if (ethernet_init(&ethernet) != PROTOCOL_STATUS_OK || mqtt_init(&mqtt) != PROTOCOL_STATUS_OK) {
        return 1;
    }
    mqtt_connect(&mqtt, connect_packet, ARRAY_SIZE(connect_packet), broker_reply, sizeof(broker_reply));
    mqtt_publish(&mqtt, publish_packet, ARRAY_SIZE(publish_packet));
    return 0;
}
