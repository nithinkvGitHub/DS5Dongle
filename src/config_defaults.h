//
// User defaults — edit this file and rebuild to change factory settings.
// Saved flash config overrides these until config_version changes or flash is erased.
//

#ifndef DS5_BRIDGE_CONFIG_DEFAULTS_H
#define DS5_BRIDGE_CONFIG_DEFAULTS_H

// Haptic gain [1.0, 2.0]
#define CONFIG_DEFAULT_HAPTICS_GAIN           1.25f

// Speaker / headset volume [0, 127]
#define CONFIG_DEFAULT_SPEAKER_VOLUME         100
#define CONFIG_DEFAULT_HEADSET_VOLUME         100

// Speaker pre-gain [0, 7] (0 = auto)
#define CONFIG_DEFAULT_SPEAKER_GAIN           2

// Audio buffer length [16, 128]
#define CONFIG_DEFAULT_AUDIO_BUFFER_LENGTH    40

// Auto-disconnect after inactivity [5, 60] minutes (0 = disabled)
#define CONFIG_DEFAULT_INACTIVE_TIME          10

// 0: 250 Hz, 1: 500 Hz, 2: real-time
#define CONFIG_DEFAULT_POLLING_RATE_MODE      2

// Wake host from DS5 input via USB remote wakeup (PS button)
#define CONFIG_DEFAULT_ENABLE_WAKE            1

// --- upstream v5 schema defaults (edit if needed) ---

#define CONFIG_DEFAULT_DISABLE_PICO_LED       0
#define CONFIG_DEFAULT_CONTROLLER_MODE        2   // 0: DS5, 1: DSE, 2: Auto
#define CONFIG_DEFAULT_ENABLE_USB_SN          0
#define CONFIG_DEFAULT_PS_SHORTCUT_ENABLED    0
#define CONFIG_DEFAULT_DISABLE_MIC            0
#define CONFIG_DEFAULT_DISABLE_SPEAKER        0
#define CONFIG_DEFAULT_TRIGGER_REDUCE           0   // 0 = auto
#define CONFIG_DEFAULT_LOCK_VOLUME            0

#endif // DS5_BRIDGE_CONFIG_DEFAULTS_H
