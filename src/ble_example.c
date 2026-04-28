#include "protocol_common.h"
#include "protocol_drivers.h"

#include <string.h>

#define BLE_ADV_FLAGS_LE_GENERAL_DISCOVERABLE 0x02u
#define BLE_ADV_FLAGS_BR_EDR_NOT_SUPPORTED 0x04u
#define BLE_GATT_PROP_READ 0x02u
#define BLE_GATT_PROP_WRITE 0x08u
#define BLE_GATT_PROP_NOTIFY 0x10u

/* These roles model the common product split: a peripheral usually hosts the
 * GATT database while a central usually discovers and consumes it. */
typedef enum {
    BLE_ROLE_PERIPHERAL = 0,
    BLE_ROLE_CENTRAL = 1
} ble_role_t;

/* The demo uses a tiny local event model so the same high-level BLE flow can
 * run on desktop mocks and embedded hook points. */
typedef enum {
    BLE_GAP_EVENT_SCAN_RESULT = 0x01u,
    BLE_GAP_EVENT_CONNECTED = 0x02u,
    BLE_GAP_EVENT_SUBSCRIBED = 0x03u,
    BLE_GAP_EVENT_WRITE_REQUEST = 0x04u,
    BLE_GAP_EVENT_NOTIFICATION_RECEIVED = 0x05u
} ble_gap_event_type_t;

struct ble_gap_event {
    ble_gap_event_type_t event_type;
    uint8_t peer_addr[6];
    int8_t rssi_dbm;
    uint8_t value[20];
    size_t value_length;
};

struct ble_gatt_characteristic {
    uint16_t declaration_handle;
    uint16_t value_handle;
    uint16_t uuid16;
    uint8_t properties;
    uint8_t value[20];
    size_t value_length;
};

struct ble_gatt_service {
    uint16_t start_handle;
    uint16_t end_handle;
    uint16_t uuid16;
    struct ble_gatt_characteristic characteristic;
};

struct ble_session {
    ble_driver_t driver;
    ble_role_t role;
    const char *device_name;
    struct ble_gatt_service service;
};

static int ble_platform_init(struct ble_session *session);
static int ble_platform_start_advertising(struct ble_session *session,
                                          const uint8_t *adv_data,
                                          size_t adv_length);
static int ble_platform_start_scan(struct ble_session *session);
static int ble_platform_connect(struct ble_session *session, const uint8_t *peer_addr);
static int ble_platform_poll_event(struct ble_session *session, struct ble_gap_event *event);
static int ble_platform_notify(struct ble_session *session, uint16_t value_handle,
                               const uint8_t *data, size_t length);
static int ble_platform_discover_primary_service(struct ble_session *session, uint16_t uuid16);
static int ble_platform_discover_characteristic(struct ble_session *session, uint16_t uuid16);
static int ble_platform_read_characteristic(struct ble_session *session,
                                            uint16_t value_handle,
                                            uint8_t *data,
                                            size_t *length);
static int ble_platform_write_characteristic(struct ble_session *session,
                                             uint16_t value_handle,
                                             const uint8_t *data,
                                             size_t length);
static int ble_platform_enable_notifications(struct ble_session *session, uint16_t cccd_handle);

/* Render a BLE device address in the usual colon-separated order. */
static void ble_print_addr(const uint8_t *addr)
{
    printf("%02X:%02X:%02X:%02X:%02X:%02X",
           addr[5], addr[4], addr[3], addr[2], addr[1], addr[0]);
}

/* Populate one small demo GATT database that both the server-side and
 * client-side flows can reason about consistently. */
static void ble_init_demo_database(struct ble_session *session)
{
    /* Handles start at 0x0010 here simply to look like a realistic ATT table
     * instead of starting at zero. The exact values are demo choices. */
    session->service.start_handle = 0x0010u;
    session->service.end_handle = 0x0014u;

    /* 0x180A is the standard Device Information Service UUID. It is familiar
     * to BLE developers and keeps the example grounded in real GATT structure. */
    session->service.uuid16 = 0x180Au;
    session->service.characteristic.declaration_handle = 0x0011u;
    session->service.characteristic.value_handle = 0x0012u;

    /* 0x2A57 is reused here as a recognizable 16-bit characteristic UUID so
     * the example demonstrates discovery by UUID. In a production profile you
     * would choose a UUID that exactly matches your data model. */
    session->service.characteristic.uuid16 = 0x2A57u;

    /* Read, write, and notify are enabled together so one sample can exercise
     * the three most common client-server interactions without extra services. */
    session->service.characteristic.properties = BLE_GATT_PROP_READ |
                                                 BLE_GATT_PROP_WRITE |
                                                 BLE_GATT_PROP_NOTIFY;

    /* "25.4C" is a human-readable sensor-like payload so read, write, and
     * notification logs are easy to interpret when the demo runs. */
    memcpy(session->service.characteristic.value, "25.4C", 5u);
    session->service.characteristic.value_length = 5u;
}

/* Print the local GATT layout so the reader can see what the peripheral is
 * exposing before the client starts discovery. */
static void ble_log_gatt_database(const struct ble_session *session)
{
    printf("[gatt service] uuid=0x%04X handles=0x%04X-0x%04X\n",
           session->service.uuid16,
           session->service.start_handle,
           session->service.end_handle);
    printf("[gatt char] uuid=0x%04X value_handle=0x%04X props=0x%02X value=\"%.*s\"\n",
           session->service.characteristic.uuid16,
           session->service.characteristic.value_handle,
           session->service.characteristic.properties,
           (int)session->service.characteristic.value_length,
           session->service.characteristic.value);
}

/* Demonstrate how a peripheral behaves when it also owns the GATT server:
 * advertise, accept a connection, process a client write, and send a notify. */
static int ble_run_peripheral_server(struct ble_session *session)
{
    /* Advertising data uses standard AD structures:
     * - 0x01 Flags with general discoverable + BR/EDR not supported
     * - 0x09 Complete Local Name with "Node"
     * - 0x03 Complete List of 16-bit Service UUIDs with 0x180A
     * The values are chosen to look like a normal peripheral advertisement. */
    static const uint8_t advertisement[] = {
        0x02, 0x01, BLE_ADV_FLAGS_LE_GENERAL_DISCOVERABLE | BLE_ADV_FLAGS_BR_EDR_NOT_SUPPORTED,
        0x05, 0x09, 'N', 'o', 'd', 'e',
        0x03, 0x03, 0x0Au, 0x18u
    };
    struct ble_gap_event event;

    /* The notify payload is intentionally different from the initial value so
     * readers can see that the server pushed an updated measurement. */
    static const uint8_t notify_value[] = { '2', '6', '.', '1', 'C' };

    protocol_step("Peripheral role: expose a GATT server and advertise its presence.");
    ble_log_gatt_database(session);

    if (ble_platform_start_advertising(session, advertisement, ARRAY_SIZE(advertisement)) != 0) {
        return 1;
    }

    memset(&event, 0, sizeof(event));
    if (ble_platform_poll_event(session, &event) > 0 &&
        event.event_type == BLE_GAP_EVENT_CONNECTED) {
        printf("[peripheral] central connected peer=");
        ble_print_addr(event.peer_addr);
        printf(" rssi=%d dBm\n", event.rssi_dbm);
    }

    memset(&event, 0, sizeof(event));
    if (ble_platform_poll_event(session, &event) > 0 &&
        event.event_type == BLE_GAP_EVENT_SUBSCRIBED) {
        printf("[peripheral] client enabled notifications on handle 0x%04X\n",
               session->service.characteristic.value_handle);
    }

    memset(&event, 0, sizeof(event));
    if (ble_platform_poll_event(session, &event) > 0 &&
        event.event_type == BLE_GAP_EVENT_WRITE_REQUEST) {
        memcpy(session->service.characteristic.value, event.value, event.value_length);
        session->service.characteristic.value_length = event.value_length;
        printf("[peripheral] client wrote characteristic value=\"%.*s\"\n",
               (int)event.value_length,
               event.value);
    }

    protocol_step("Peripheral sends a notification after its application updates sensor data.");
    memcpy(session->service.characteristic.value, notify_value, sizeof(notify_value));
    session->service.characteristic.value_length = sizeof(notify_value);
    return ble_platform_notify(session,
                               session->service.characteristic.value_handle,
                               session->service.characteristic.value,
                               session->service.characteristic.value_length) == 0 ? 0 : 1;
}

/* Demonstrate how a central behaves when it also acts as a GATT client:
 * scan, connect, discover, read, write, and subscribe for notifications. */
static int ble_run_central_client(struct ble_session *session)
{
    struct ble_gap_event event;
    uint8_t read_value[20] = { 0 };
    size_t read_length = 0;

    protocol_step("Central role: scan, connect, discover services, and act as a GATT client.");

    if (ble_platform_start_scan(session) != 0) {
        return 1;
    }

    memset(&event, 0, sizeof(event));
    if (ble_platform_poll_event(session, &event) <= 0 ||
        event.event_type != BLE_GAP_EVENT_SCAN_RESULT) {
        return 1;
    }

    printf("[central] found advertiser peer=");
    ble_print_addr(event.peer_addr);
    printf(" rssi=%d dBm\n", event.rssi_dbm);

    if (ble_platform_connect(session, event.peer_addr) != 0) {
        return 1;
    }

    if (ble_platform_discover_primary_service(session, session->service.uuid16) != 0) {
        return 1;
    }
    if (ble_platform_discover_characteristic(session, session->service.characteristic.uuid16) != 0) {
        return 1;
    }
    if (ble_platform_read_characteristic(session,
                                         session->service.characteristic.value_handle,
                                         read_value,
                                         &read_length) != 0) {
        return 1;
    }

    printf("[central] read characteristic value=\"%.*s\"\n", (int)read_length, read_value);

    protocol_step("Central writes a new control point value to the peripheral.");
    /* "27.0C" is used as a clear client-originated update so the write is
     * visually distinct from the initial server value and the later notify. */
    if (ble_platform_write_characteristic(session,
                                          session->service.characteristic.value_handle,
                                          (const uint8_t *)"27.0C",
                                          5u) != 0) {
        return 1;
    }

    protocol_step("Central subscribes to notifications and waits for one asynchronous update.");
    /* 0x0013 is treated as the CCCD handle immediately after the value handle,
     * which mirrors the common GATT layout of characteristic value then CCCD. */
    if (ble_platform_enable_notifications(session, 0x0013u) != 0) {
        return 1;
    }

    memset(&event, 0, sizeof(event));
    if (ble_platform_poll_event(session, &event) > 0 &&
        event.event_type == BLE_GAP_EVENT_NOTIFICATION_RECEIVED) {
        printf("[central] notification value=\"%.*s\"\n",
               (int)event.value_length,
               event.value);
    }

    return 0;
}

#ifdef BLE_PLATFORM_EMBEDDED
/* Initialize the BLE stack for the selected role on a real target. */
static int ble_platform_init(struct ble_session *session)
{
    /*
     * Replace this block with your target BLE stack bring-up:
     * - power the radio and configure clocks
     * - initialize controller and host stack
     * - register GAP callbacks and GATT database
     * - choose behavior based on session->role
     */
    printf("[embedded] init role=%s name=%s\n",
           session->role == BLE_ROLE_PERIPHERAL ? "peripheral" : "central",
           session->device_name);
    return 0;
}

/* Start peripheral advertising using the target BLE SDK. */
static int ble_platform_start_advertising(struct ble_session *session,
                                          const uint8_t *adv_data,
                                          size_t adv_length)
{
    /*
     * Peripheral path examples:
     * - Zephyr: bt_le_adv_start(...)
     * - ESP-IDF: esp_ble_gap_start_advertising(...)
     * - STM32WB: aci_gap_set_discoverable(...)
     */
    (void)session;
    (void)adv_data;
    (void)adv_length;
    protocol_step("Embedded stack would now enter advertising state.");
    return 0;
}

/* Start central-side scanning using the target BLE SDK. */
static int ble_platform_start_scan(struct ble_session *session)
{
    /*
     * Central path examples:
     * - Zephyr: bt_le_scan_start(...)
     * - ESP-IDF: esp_ble_gap_start_scanning(...)
     */
    (void)session;
    protocol_step("Embedded stack would now start scanning.");
    return 0;
}

/* Ask the embedded central to initiate a connection to the chosen advertiser. */
static int ble_platform_connect(struct ble_session *session, const uint8_t *peer_addr)
{
    (void)session;
    (void)peer_addr;
    protocol_step("Embedded central would issue a create-connection procedure.");
    return 0;
}

/* Return one synthetic embedded event at a time so the sample can document
 * expected role behavior without needing a full vendor stack in this repo. */
static int ble_platform_poll_event(struct ble_session *session, struct ble_gap_event *event)
{
    /*
     * In real firmware this function would be driven by callbacks or an RTOS queue.
     * The embedded demo returns deterministic events so the sample remains readable.
     */
    static int peripheral_step = 0;
    static int central_step = 0;

    memset(event, 0, sizeof(*event));
    if (session->role == BLE_ROLE_PERIPHERAL) {
        if (peripheral_step == 0) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_CONNECTED;
            event->peer_addr[0] = 0x66u;
            event->peer_addr[1] = 0x55u;
            event->peer_addr[2] = 0x44u;
            event->peer_addr[3] = 0x33u;
            event->peer_addr[4] = 0x22u;
            event->peer_addr[5] = 0x11u;
            event->rssi_dbm = -48;
            return 1;
        }
        if (peripheral_step == 1) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_SUBSCRIBED;
            return 1;
        }
        if (peripheral_step == 2) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_WRITE_REQUEST;
            memcpy(event->value, "25.9C", 5u);
            event->value_length = 5u;
            return 1;
        }
        return 0;
    }

    if (central_step == 0) {
        central_step++;
        event->event_type = BLE_GAP_EVENT_SCAN_RESULT;
        event->peer_addr[0] = 0xA6u;
        event->peer_addr[1] = 0xB5u;
        event->peer_addr[2] = 0xC4u;
        event->peer_addr[3] = 0xD3u;
        event->peer_addr[4] = 0xE2u;
        event->peer_addr[5] = 0xF1u;
        event->rssi_dbm = -41;
        return 1;
    }
    if (central_step == 1) {
        central_step++;
        event->event_type = BLE_GAP_EVENT_NOTIFICATION_RECEIVED;
        memcpy(event->value, "26.1C", 5u);
        event->value_length = 5u;
        return 1;
    }
    return 0;
}

/* Emit a server-side notification on the selected characteristic value handle. */
static int ble_platform_notify(struct ble_session *session, uint16_t value_handle,
                               const uint8_t *data, size_t length)
{
    (void)session;
    printf("[embedded notify] handle=0x%04X value=\"%.*s\"\n",
           value_handle,
           (int)length,
           data);
    return 0;
}

/* Discover a primary service by UUID from the central side. */
static int ble_platform_discover_primary_service(struct ble_session *session, uint16_t uuid16)
{
    (void)session;
    printf("[embedded discover service] uuid=0x%04X\n", uuid16);
    return 0;
}

/* Discover a characteristic by UUID after the service is known. */
static int ble_platform_discover_characteristic(struct ble_session *session, uint16_t uuid16)
{
    (void)session;
    printf("[embedded discover char] uuid=0x%04X\n", uuid16);
    return 0;
}

/* Read a characteristic value from the connected peripheral as a GATT client. */
static int ble_platform_read_characteristic(struct ble_session *session,
                                            uint16_t value_handle,
                                            uint8_t *data,
                                            size_t *length)
{
    (void)session;
    (void)value_handle;
    memcpy(data, "25.4C", 5u);
    *length = 5u;
    return 0;
}

/* Write a characteristic value from the central to the peripheral. */
static int ble_platform_write_characteristic(struct ble_session *session,
                                             uint16_t value_handle,
                                             const uint8_t *data,
                                             size_t length)
{
    (void)session;
    printf("[embedded write char] handle=0x%04X value=\"%.*s\"\n",
           value_handle,
           (int)length,
           data);
    return 0;
}

/* Enable notifications by writing the CCCD with the standard notify bit set. */
static int ble_platform_enable_notifications(struct ble_session *session, uint16_t cccd_handle)
{
    (void)session;
    printf("[embedded write cccd] handle=0x%04X value=0x0001\n", cccd_handle);
    return 0;
}
#else
/* Initialize the mock BLE backend so the role flows can be exercised on PC. */
static int ble_platform_init(struct ble_session *session)
{
    protocol_step("Initialize desktop BLE mock transport.");
    printf("[desktop] role=%s name=%s\n",
           session->role == BLE_ROLE_PERIPHERAL ? "peripheral" : "central",
           session->device_name);
    return ble_init(&session->driver) == PROTOCOL_STATUS_OK ? 0 : -1;
}

/* Send the demo advertisement through the mock radio path. */
static int ble_platform_start_advertising(struct ble_session *session,
                                          const uint8_t *adv_data,
                                          size_t adv_length)
{
    return ble_send(&session->driver, adv_data, adv_length) >= 0 ? 0 : -1;
}

/* Start a mock scan using a short synthetic payload to represent the request. */
static int ble_platform_start_scan(struct ble_session *session)
{
    /* The bytes are arbitrary demo markers, not a literal over-the-air BLE PDU.
     * They just let the mock backend show "scan started" traffic. */
    static const uint8_t scan_request[] = { 0x03, 0x0C, 0x00 };

    return ble_send(&session->driver, scan_request, ARRAY_SIZE(scan_request)) >= 0 ? 0 : -1;
}

/* Send a mock connect request that carries the discovered peer address. */
static int ble_platform_connect(struct ble_session *session, const uint8_t *peer_addr)
{
    uint8_t connect_request[8];

    /* 0x05 is a demo opcode used only inside this mock layer so the log can
     * distinguish "connect" traffic from scan or GATT operations. */
    connect_request[0] = 0x05u;
    memcpy(&connect_request[1], peer_addr, 6u);
    connect_request[7] = 0x01u;
    return ble_send(&session->driver, connect_request, sizeof(connect_request)) >= 0 ? 0 : -1;
}

/* Convert generic mock radio input into deterministic GAP/GATT events for the
 * peripheral and central role demonstrations. */
static int ble_platform_poll_event(struct ble_session *session, struct ble_gap_event *event)
{
    static int peripheral_step = 0;
    static int central_step = 0;
    uint8_t raw[8] = { 0 };

    if (ble_receive(&session->driver, raw, sizeof(raw)) < 0) {
        return -1;
    }

    memset(event, 0, sizeof(*event));
    if (session->role == BLE_ROLE_PERIPHERAL) {
        if (peripheral_step == 0) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_CONNECTED;
            event->peer_addr[0] = 0xA6u;
            event->peer_addr[1] = 0xB5u;
            event->peer_addr[2] = 0xC4u;
            event->peer_addr[3] = 0xD3u;
            event->peer_addr[4] = raw[0];
            event->peer_addr[5] = raw[1];
            event->rssi_dbm = -38;
            return 1;
        }
        if (peripheral_step == 1) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_SUBSCRIBED;
            return 1;
        }
        if (peripheral_step == 2) {
            peripheral_step++;
            event->event_type = BLE_GAP_EVENT_WRITE_REQUEST;
            memcpy(event->value, "25.9C", 5u);
            event->value_length = 5u;
            return 1;
        }
        return 0;
    }

    if (central_step == 0) {
        central_step++;
        event->event_type = BLE_GAP_EVENT_SCAN_RESULT;
        event->peer_addr[0] = 0xA6u;
        event->peer_addr[1] = 0xB5u;
        event->peer_addr[2] = 0xC4u;
        event->peer_addr[3] = 0xD3u;
        event->peer_addr[4] = raw[0];
        event->peer_addr[5] = raw[1];
        event->rssi_dbm = -35;
        return 1;
    }
    if (central_step == 1) {
        central_step++;
        event->event_type = BLE_GAP_EVENT_NOTIFICATION_RECEIVED;
        memcpy(event->value, "26.1C", 5u);
        event->value_length = 5u;
        return 1;
    }
    return 0;
}

/* Build a tiny demo notification payload: handle followed by characteristic
 * value bytes, which is enough for this mock transport to be illustrative. */
static int ble_platform_notify(struct ble_session *session, uint16_t value_handle,
                               const uint8_t *data, size_t length)
{
    uint8_t payload[24];

    payload[0] = (uint8_t)(value_handle & 0xFFu);
    payload[1] = (uint8_t)((value_handle >> 8) & 0xFFu);
    memcpy(&payload[2], data, length);
    return ble_send(&session->driver, payload, length + 2u) >= 0 ? 0 : -1;
}

/* Issue a mock "discover primary service by UUID" request from the client. */
static int ble_platform_discover_primary_service(struct ble_session *session, uint16_t uuid16)
{
    /* 0x10 is only a local demo opcode that marks service discovery in logs. */
    uint8_t request[] = { 0x10u, (uint8_t)(uuid16 & 0xFFu), (uint8_t)(uuid16 >> 8) };
    return ble_send(&session->driver, request, ARRAY_SIZE(request)) >= 0 ? 0 : -1;
}

/* Issue a mock "discover characteristic by UUID" request from the client. */
static int ble_platform_discover_characteristic(struct ble_session *session, uint16_t uuid16)
{
    /* 0x11 is a local demo opcode for characteristic discovery. */
    uint8_t request[] = { 0x11u, (uint8_t)(uuid16 & 0xFFu), (uint8_t)(uuid16 >> 8) };
    return ble_send(&session->driver, request, ARRAY_SIZE(request)) >= 0 ? 0 : -1;
}

/* Read the current characteristic value from the demo database after sending
 * a mock request that stands in for an ATT read operation. */
static int ble_platform_read_characteristic(struct ble_session *session,
                                            uint16_t value_handle,
                                            uint8_t *data,
                                            size_t *length)
{
    /* 0x0A is another local mock opcode used to label ATT-like reads. */
    uint8_t request[] = { 0x0Au, (uint8_t)(value_handle & 0xFFu), (uint8_t)(value_handle >> 8) };

    if (ble_send(&session->driver, request, ARRAY_SIZE(request)) < 0) {
        return -1;
    }
    memcpy(data, session->service.characteristic.value, session->service.characteristic.value_length);
    *length = session->service.characteristic.value_length;
    return 0;
}

/* Write a new characteristic value into the demo database after emitting a
 * mock request that represents a client write. */
static int ble_platform_write_characteristic(struct ble_session *session,
                                             uint16_t value_handle,
                                             const uint8_t *data,
                                             size_t length)
{
    uint8_t request[24];

    /* 0x12 is the local mock opcode for writes, reused for both attribute
     * writes and CCCD writes to keep the fake transport small. */
    request[0] = 0x12u;
    request[1] = (uint8_t)(value_handle & 0xFFu);
    request[2] = (uint8_t)(value_handle >> 8);
    memcpy(&request[3], data, length);
    memcpy(session->service.characteristic.value, data, length);
    session->service.characteristic.value_length = length;
    return ble_send(&session->driver, request, length + 3u) >= 0 ? 0 : -1;
}

/* Enable notifications by writing 0x0001 to the CCCD, which is the standard
 * GATT value for the notification enable bit. */
static int ble_platform_enable_notifications(struct ble_session *session, uint16_t cccd_handle)
{
    uint8_t request[] = { 0x12u, (uint8_t)(cccd_handle & 0xFFu), (uint8_t)(cccd_handle >> 8), 0x01u, 0x00u };
    return ble_send(&session->driver, request, ARRAY_SIZE(request)) >= 0 ? 0 : -1;
}
#endif

/* Run both role perspectives in one executable so a reader can compare how
 * peripheral/server logic differs from central/client logic. */
int main(void)
{
    struct ble_session peripheral = {
        { "BLE", PROTOCOL_BACKEND_MOCK, 0, 0 },
        BLE_ROLE_PERIPHERAL,
        "Node-Peripheral",
        { 0 }
    };
    struct ble_session central = {
        { "BLE", PROTOCOL_BACKEND_MOCK, 0, 0 },
        BLE_ROLE_CENTRAL,
        "Node-Central",
        { 0 }
    };

    protocol_banner("BLE");

    ble_init_demo_database(&peripheral);
    ble_init_demo_database(&central);

    protocol_step("Run the peripheral/server flow first so the role responsibilities are visible.");
    if (ble_platform_init(&peripheral) != 0 || ble_run_peripheral_server(&peripheral) != 0) {
        return 1;
    }

    protocol_step("Run the central/client flow next using the same service model from the client side.");
    if (ble_platform_init(&central) != 0 || ble_run_central_client(&central) != 0) {
        return 1;
    }

    return 0;
}
