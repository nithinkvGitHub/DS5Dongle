#include "ble_beacon.h"
#include <cstdio>
#include <cstring>
#include "btstack.h"

// Complete Local Name: "DualSense Wireless Controller" (29 chars)
// Total AD structure size: 1 byte len + 1 byte type + 29 bytes chars = 31 bytes (exact max legacy BLE adv size)
static const uint8_t adv_data[] = {
    0x1E, BLUETOOTH_DATA_TYPE_COMPLETE_LOCAL_NAME,
    'D','u','a','l','S','e','n','s','e',' ',
    'W','i','r','e','l','e','s','s',' ',
    'C','o','n','t','r','o','l','l','e','r'
};

// Scan response data containing flags
static const uint8_t scan_resp_data[] = {
    0x02, BLUETOOTH_DATA_TYPE_FLAGS, 0x06
};

static btstack_timer_source_t beacon_stop_timer;
static bool beacon_active = false;

static void stop_beacon_timer_cb(btstack_timer_source_t *ts) {
    (void)ts;
    ble_beacon_stop();
}

void ble_beacon_init(void) {
    beacon_active = false;
}

void ble_beacon_trigger(void) {
    if (!beacon_active) {
        beacon_active = true;
        printf("[BLE_BEACON] Starting 3s wake advertisement\n");

        // 30ms to 60ms advertising interval (0x0030 to 0x0060 * 0.625ms = 30ms-60ms)
        // adv_type: 0 (ADV_IND - Connectable undirected advertising)
        // channel_map: 0x07 (channels 37, 38, 39)
        gap_advertisements_set_params(0x0030, 0x0060, 0, 0, NULL, 0x07, 0x00);
        gap_advertisements_set_data(sizeof(adv_data), (uint8_t*)adv_data);
        gap_scan_response_set_data(sizeof(scan_resp_data), (uint8_t*)scan_resp_data);
        gap_advertisements_enable(1);

        btstack_run_loop_remove_timer(&beacon_stop_timer);
        btstack_run_loop_set_timer_handler(&beacon_stop_timer, stop_beacon_timer_cb);
        btstack_run_loop_set_timer(&beacon_stop_timer, 3000);
        btstack_run_loop_add_timer(&beacon_stop_timer);
    }
}

void ble_beacon_stop(void) {
    if (beacon_active) {
        btstack_run_loop_remove_timer(&beacon_stop_timer);
        gap_advertisements_enable(0);
        beacon_active = false;
        printf("[BLE_BEACON] Stopped wake advertisement\n");
    }
}
