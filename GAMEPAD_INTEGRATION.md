# GamepadCore Integration Guide for Pico2W DS5 Bridge

## Overview

This branch integrates the **Dualsense-Multiplatform** library into the DS5Dongle project, unlocking 5 major enhancements:

### 5 Enhancements Implemented

#### 1. **Core Library Integration + Multi-Controller Support**

- `gamepad_integration.h/cpp` - Singleton interface to GamepadCore library
- Policy-based architecture for platform abstraction
- Foundation for multi-controller support (DualSense, DualShock 4, future devices)
- **Location**: `Source/Public/GCore/` - Full GamepadCore library
- **Location**: `Source/Private/GImplementations/` - HID protocol implementations

#### 2. **Motion Sensors (6-Axis IMU)**

- Gyroscope: Rotational velocity (deg/s)
- Accelerometer: Linear acceleration (G units)
- Derived orientation: pitch, roll, yaw
- **Usage**: Gesture recognition, motion-based controls, orientation tracking
- **Example**: `gamepad_integration_examples.cpp::Example_MotionSensors()`

#### 3. **Touchpad Multi-Touch Support**

- Up to 2 simultaneous fingers
- Coordinates (X, Y) normalized to touchpad surface
- Velocity vectors (vX, vY) for swipe detection
- Click detection
- **Usage**: Gesture controls, menu navigation, advanced input
- **Example**: `gamepad_integration_examples.cpp::Example_Touchpad()`

#### 4. **Adaptive Triggers (Multiple Modes)**

Available modes:

- **Standard**: Normal trigger behavior
- **GameCube**: Weapon-style snap (immediate resistance)
- **Resistance**: Fixed tension from start zone
- **Pulse**: Rhythmic haptic feedback
- **Vibration**: Variable rumble pattern
- **Weapon**: Semi-automatic fire simulation
- **Bow**: String tension effect
- **Gallop**: Rhythmic stepping pattern
- **Machine Gun**: Rapid pulse pattern

**Usage**: Weapon recoil, vehicle simulation, puzzle feedback
**Example**: `gamepad_integration_examples.cpp::Example_AdaptiveTriggers()`

#### 5. **Audio-to-Haptics Pipeline**

- Real-time audio buffer → haptic motor conversion
- Supports multiple audio formats:
  - 8-bit PCM
  - Float (-1.0 to 1.0)
  - Multi-channel audio
- Dual motor control for stereo haptic effects
- **Usage**: Immersive sound-based haptics for games/audio apps
- **Example**: `gamepad_integration_examples.cpp::Example_AudioToHaptics()`

---

## Architecture

### Directory Structure

```
DS5Dongle/
├── Source/                          # GamepadCore Library (Dualsense-Multiplatform)
│   ├── Public/
│   │   └── GCore/                  # Core interfaces & types
│   │       ├── Interfaces/         # IGamepadBase, IGamepadTrigger, etc.
│   │       ├── Types/              # DSCoreTypes, structs
│   │       └── Templates/          # Device registry patterns
│   └── Private/
│       └── GImplementations/       # Platform-specific implementations
│
├── src/                            # Pico2W Integration & Examples
│   ├── gamepad_integration.h/cpp   # Main integration interface
│   ├── pico_platform.h             # Pico2W platform layer
│   └── gamepad_integration_examples.cpp  # Usage examples
│
└── lib/
    └── gamepad-core/              # GamepadCore static library build
```

### Integration Points

#### 1. Initialize GamepadCore

```cpp
auto& integration = GamepadIntegration::Get();
if (integration.Initialize()) {
    printf("GamepadCore initialized successfully\n");
}
```

#### 2. Main Update Loop

```cpp
void main_loop() {
    while (true) {
        integration.Update(delta_time);

        const auto& state = integration.GetState();
        // Use state.buttons, state.analog, state.motion, state.touchpad, etc.
    }
}
```

#### 3. Feature Access

```cpp
// Access specific features
auto triggers = integration.GetTriggerControl();
auto lightbar = integration.GetLightbarControl();
auto haptics = integration.GetHapticsControl();
auto sensors = integration.GetSensorControl();
auto touchpad = integration.GetTouchControl();
```

---

## Building

### With GamepadCore Library

Add to your Pico2W CMakeLists.txt:

```cmake
# Include GamepadCore library
add_subdirectory(lib/gamepad-core)

# Your firmware target
add_executable(ds5-bridge
    src/main.cpp
    src/gamepad_integration.cpp
    src/pico_platform.cpp
    # ... other sources
)

# Link GamepadCore library
target_link_libraries(ds5-bridge PUBLIC GamepadCore)

# Include headers
target_include_directories(ds5-bridge PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Public
)
```

---

## Feature Usage Examples

### Example 1: Motion-Based Aiming

```cpp
auto& state = integration.GetState();
if (integration.HasMotionSensors()) {
    float yaw_velocity = state.motion.gyroscope.z;  // Twist on Z axis
    // Apply to in-game camera rotation
}
```

### Example 2: Trigger Effects in Game

```cpp
// Weapon firing with adaptive trigger feedback
if (player_fires_weapon()) {
    auto triggers = integration.GetTriggerControl();
    if (triggers) {
        triggers->SetGameCube(EDSGamepadHand::Right);  // Weapon snap
    }
}
```

### Example 3: Visual Status with Lightbar

```cpp
// Player health indication
auto lightbar = integration.GetLightbarControl();
if (lightbar) {
    if (player.health > 75) {
        lightbar->SetLightbar(DSCoreTypes::FDSColor{0, 255, 0, 255});  // Green
    } else if (player.health > 25) {
        lightbar->SetLightbar(DSCoreTypes::FDSColor{255, 255, 0, 255});  // Yellow
    } else {
        lightbar->SetLightbar(DSCoreTypes::FDSColor{255, 0, 0, 255});  // Red
    }
}
```

### Example 4: Audio-Driven Haptics

```cpp
// Feed game audio to haptics
std::vector<uint8_t> game_audio_frame;
if (audio_engine.capture_frame(game_audio_frame)) {
    auto haptics = integration.GetHapticsControl();
    if (haptics) {
        haptics->AudioHapticUpdate(game_audio_frame);
    }
}
```

---

## Files Modified/Created

- ✅ `Source/` - Dualsense-Multiplatform library (policy-based architecture)
- ✅ `src/gamepad_integration.h/cpp` - Main integration interface (all 5 enhancements)
- ✅ `src/pico_platform.h` - Pico2W platform hardware layer
- ✅ `src/gamepad_integration_examples.cpp` - Complete usage examples
- ✅ `lib/gamepad-core/` - Compiled library with CMake build config

---

## Next Steps

1. **Integrate into Bluetooth layer** (`src/bt.cpp`):
   - Feed HID input reports to `gamepad_integration.ProcessInputReport()`
   - Generate output reports via `gamepad_integration.GenerateOutputReport()`

2. **Audio pipeline** (`src/audio.cpp`):
   - Capture audio frames
   - Feed to `GetHapticsControl()->AudioHapticUpdate()`

3. **Main loop** (`src/main.cpp`):
   - Call `GamepadIntegration::Get().Update(delta_time)`
   - Use state for game logic

4. **Build & Test**:
   - Compile with `lib/gamepad-core/` included
   - Flash to Pico2W
   - Test each feature (motion, touchpad, triggers, lightbar, audio haptics)

---

## References

- **Dualsense-Multiplatform**: https://github.com/rafaelvaloto/Dualsense-Multiplatform
- **GamepadCore Architecture**: Policy-based design for platform abstraction
- **DualSense HID Protocol**: 64-byte reports with 17 buttons, analog sticks, triggers, IMU, touchpad, LED, haptics

---

## License

This integration maintains MIT license compatibility with both projects.
