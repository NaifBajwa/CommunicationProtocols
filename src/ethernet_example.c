#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate an application payload flowing across an Ethernet-backed TCP
 * connection rather than raw frame crafting. */
int main(void)
{
    /* A small HTTP health probe is easy to recognize and commonly used when
     * validating that a networked device is alive and reachable. */
    const uint8_t request[] = "GET /health HTTP/1.1\r\nHost: device.local\r\n\r\n";

    /* Sixteen bytes is enough for a tiny mock reply while keeping the example
     * focused on transport flow instead of application parsing. */
    uint8_t response[16] = { 0 };
    ethernet_driver_t ethernet = { PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("Ethernet");
    protocol_step("Send a simple TCP payload through an Ethernet stack.");
    if (ethernet_init(&ethernet) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* The endpoint uses a private-lan IP and TCP port 80 because those values
     * are immediately recognizable in an embedded web-service example. */
    ethernet_send(&ethernet, "tcp://192.168.1.50:80", request, ARRAY_SIZE(request) - 1u);
    ethernet_receive(&ethernet, "tcp://192.168.1.50:80", response, sizeof(response));
    return 0;
}
