#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate an application-level Zigbee cluster command exchange. */
int main(void)
{
    /* The bytes are a compact placeholder cluster command payload. They are not
     * bound to one specific Zigbee profile so the example stays vendor-neutral
     * while still looking like a framed application message. */
    const uint8_t cluster_cmd[] = { 0x11, 0x22, 0x33, 0x44, 0x55 };

    /* A small ACK buffer is enough to show that the stack returned some form of
     * application-level response or transport confirmation. */
    uint8_t ack[8] = { 0 };
    zigbee_driver_t zigbee = { "Zigbee", PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("Zigbee");
    protocol_step("Send an application cluster command on a mesh network.");
    if (zigbee_init(&zigbee) != PROTOCOL_STATUS_OK) {
        return 1;
    }
    zigbee_send(&zigbee, cluster_cmd, ARRAY_SIZE(cluster_cmd));
    zigbee_receive(&zigbee, ack, sizeof(ack));
    return 0;
}
