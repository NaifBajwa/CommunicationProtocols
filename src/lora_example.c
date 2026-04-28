#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate a small long-range telemetry uplink followed by an optional
 * downlink receive window. */
int main(void)
{
    /* The payload is intentionally short because LoRa-style applications often
     * optimize airtime. The first two bytes act like simple app metadata while
     * the trailing bytes make the payload visibly distinct in logs. */
    const uint8_t uplink[] = { 0x01, 0x00, 0xDE, 0xAD, 0xBE, 0xEF };

    /* Downlinks are often short control payloads, so an eight-byte buffer is a
     * realistic size for a compact command or acknowledgment. */
    uint8_t downlink[8] = { 0 };
    lora_driver_t lora = { "LoRa", PROTOCOL_BACKEND_MOCK, 0, 0 };

    protocol_banner("LoRa");
    protocol_step("Transmit a low-power uplink and listen for a downlink.");
    if (lora_init(&lora) != PROTOCOL_STATUS_OK) {
        return 1;
    }
    lora_send(&lora, uplink, ARRAY_SIZE(uplink));
    lora_receive(&lora, downlink, sizeof(downlink));
    return 0;
}
