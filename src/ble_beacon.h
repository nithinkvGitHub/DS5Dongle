#ifndef DS5_BLE_BEACON_H
#define DS5_BLE_BEACON_H

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize BLE beacon resources.
 */
void ble_beacon_init(void);

/**
 * @brief Trigger a 3-second isolated BLE wake beacon broadcast.
 *        Broadcasting is automatically disabled after 3 seconds.
 */
void ble_beacon_trigger(void);

/**
 * @brief Immediately stop the BLE wake beacon broadcast.
 */
void ble_beacon_stop(void);

#ifdef __cplusplus
}
#endif

#endif // DS5_BLE_BEACON_H
