#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a classic CAN control frame exchange on a shared vehicle or
 * machine bus. */
int main(void)
{
    /* Four payload bytes are enough to resemble a compact command or status
     * frame while staying easy to inspect in logs. */
    const uint8_t tx[] = { 0x10, 0x20, 0x30, 0x40 };

    /* Eight bytes matches the classic CAN maximum payload size. */
    uint8_t rx[8] = { 0 };
    uint32_t rx_id = 0;

    /* 500 kbit/s is one of the most common classic CAN bit rates in industrial
     * and automotive systems, so it is a natural demo default. */
    can_driver_t can = { 500000u, PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("CAN");
    protocol_step("Transmit a control frame and listen for a response.");
    if (can_init(&can) != PROTOCOL_STATUS_OK) {
        return 1;
    }

    /* 0x123 is just a demo standard identifier chosen to look like a normal
     * mid-priority CAN frame rather than a reserved or extreme value. */
    can_send_frame(&can, 0x123u, tx, ARRAY_SIZE(tx));
    can_receive_frame(&can, &rx_id, rx, sizeof(rx));
    return 0;
}
