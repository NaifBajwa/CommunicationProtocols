#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a simple LIN publish step from a schedule-driven network. */
int main(void)
{
    /* 0x55 is the familiar LIN sync byte, included here so the payload looks
     * like the data a reader expects to see around a LIN exchange. */
    const uint8_t frame[] = { 0x55, 0x01, 0x7F, 0x80 };

    /* 19.2 kbit/s is a common LIN baud rate and is close to what many body
     * electronics networks use in practice. */
    lin_driver_t lin = { 19200u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("LIN");
    protocol_step("Publish a simple LIN schedule frame.");
    if (lin_init(&lin) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* 0x12 is a simple protected-ID example that looks realistic without
     * depending on a particular OEM schedule table. */
    lin_publish_frame(&lin, 0x12u, frame, ARRAY_SIZE(frame));
    return 0;
}
