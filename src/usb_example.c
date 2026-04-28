#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate the standard USB control transfer used to fetch a descriptor. */
int main(void)
{
    /* This setup packet matches a GET_DESCRIPTOR request for descriptor type 1
     * (device descriptor) with a requested length of 18 bytes, which is the
     * standard size of a USB 2.0 device descriptor. */
    const uint8_t setup_packet[] = { 0x80, 0x06, 0x00, 0x01, 0x00, 0x00, 0x12, 0x00 };

    /* The buffer matches the setup packet length only to keep this mock demo
     * small. Real USB code would usually provide a buffer sized to the actual
     * descriptor length or larger. */
    uint8_t descriptor[ARRAY_SIZE(setup_packet)] = { 0 };
    usb_driver_t usb = { PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("USB");
    protocol_step("Issue a descriptor request on endpoint zero.");
    if (usb_init(&usb) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* Endpoint zero is always the default control endpoint in USB. */
    usb_transfer(&usb, 0x00u, setup_packet, descriptor, ARRAY_SIZE(setup_packet));
    return 0;
}
