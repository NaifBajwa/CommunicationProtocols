#include "protocol_common.h"
#include "protocol_drivers.h"

/* Demonstrate the control flow for joining a WLAN through a module or SDK. */
int main(void)
{
    /* Eight bytes is enough for a short mock association status such as "ACK"
     * while keeping the example focused on join flow rather than parsing. */
    uint8_t status[8] = { 0 };

    /* "Lab_AP" and "WPA2" are deliberately plain values because they map to
     * the two questions every bring-up engineer checks first: SSID and security
     * mode. */
    wifi_driver_t wifi = { PROTOCOL_BACKEND_MOCK, 0, 0, "Lab_AP", "WPA2" };

    protocol_banner("Wi-Fi");
    protocol_step("Join an access point through a Wi-Fi module control path.");
    if (wifi_init(&wifi) != PROTOCOL_STATUS_OK) {
        return 1;
    }
    wifi_join(&wifi);
    wifi_receive(&wifi, "wifi://join", status, sizeof(status));
    return 0;
}
