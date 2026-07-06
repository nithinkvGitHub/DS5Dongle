//
// GamepadCore Integration Layer for Pico2W DS5 Bridge
// Implements all 5 enhancements from Dualsense-Multiplatform library:
// 1. Core Library Integration + Multi-Controller Support
// 2. Motion Sensors (6-Axis Gyro + Accel)
// 3. Touchpad Multi-Touch
// 4. Adaptive Triggers (Multiple Modes)
// 5. Audio-to-Haptics Pipeline
//

#ifndef DS5_BRIDGE_GAMEPAD_INTEGRATION_H
#define DS5_BRIDGE_GAMEPAD_INTEGRATION_H

#include <cstdint>
#include <memory>
#include <vector>

// GamepadCore library interfaces
#include "GCore/Interfaces/Segregations/IGamepadBase.h"
#include "GCore/Interfaces/Segregations/IGamepadHaptics.h"
#include "GCore/Interfaces/Segregations/IGamepadLightbar.h"
#include "GCore/Interfaces/Segregations/IGamepadRumbles.h"
#include "GCore/Interfaces/Segregations/IGamepadSensors.h"
#include "GCore/Interfaces/Segregations/IGamepadTouch.h"
#include "GCore/Interfaces/Segregations/IGamepadTrigger.h"
#include "GCore/Types/DSCoreTypes.h"

namespace ds5
{

	//============================================================================
	// ENHANCEMENT #2: Motion Sensors (6-Axis IMU)
	//============================================================================
	struct MotionSensorState
	{
		struct
		{
			float x, y, z; // degrees/second
		} gyroscope;

		struct
		{
			float x, y, z; // G (9.81 m/s²)
		} accelerometer;

		float magnitude;
		float pitch, roll, yaw;
	};

	//============================================================================
	// ENHANCEMENT #3: Touchpad Multi-Touch Support
	//============================================================================
	struct TouchpadState
	{
		static constexpr uint8_t MAX_FINGERS = 2;

		struct Finger
		{
			bool is_active;
			uint8_t id;
			uint16_t x, y;
			float vx, vy;
		};

		Finger fingers[MAX_FINGERS];
		uint8_t active_finger_count;
		bool is_clicked;
	};

	//============================================================================
	// ENHANCEMENT #4: Adaptive Triggers
	//============================================================================
	struct AdaptiveTriggerState
	{
		uint8_t mode; // Standard, Resistance, Weapon, Bow, etc.
		uint8_t start_zone;
		uint8_t effect_strength;
		uint8_t frequency;
	};

	//============================================================================
	// ENHANCEMENT #5: Audio-to-Haptics Pipeline
	//============================================================================
	struct AudioHapticState
	{
		static constexpr size_t AUDIO_BUFFER_SIZE = 256;

		uint8_t motor_left;
		uint8_t motor_right;
		std::vector<uint8_t> audio_buffer;
		std::vector<float> audio_float_buffer;
		bool is_active;
	};

	//============================================================================
	// UNIFIED ENHANCED GAMEPAD STATE
	//============================================================================
	struct GamepadEnhancedState
	{
		// Input: Button states (17 buttons total)
		struct
		{
			bool cross, circle, square, triangle;
			bool dpad_up, dpad_down, dpad_left, dpad_right;
			bool l1, r1, l3, r3;
			bool create, options, ps_button;
			bool touchpad_click;
		} buttons;

		// Input: Analog values
		struct
		{
			float stick_left_x, stick_left_y;
			float stick_right_x, stick_right_y;
			float trigger_l2, trigger_r2;
		} analog;

		// Input: Connection state
		uint8_t battery_level;
		bool is_charging;
		bool is_connected;

		// Output: Rumble motors
		struct
		{
			uint8_t left;
			uint8_t right;
		} rumble;

		// Output: Lightbar LED
		struct
		{
			uint8_t r, g, b;
			bool enabled;
		} lightbar;

		// Output: Speaker & mute LED
		uint8_t speaker_volume;
		bool mute_led_on;

		// Enhancements
		MotionSensorState motion;
		TouchpadState touchpad;
		AdaptiveTriggerState trigger_l2, trigger_r2;
		AudioHapticState audio_haptics;
	};

	//============================================================================
	// MAIN INTEGRATION INTERFACE
	// Singleton managing GamepadCore library and all enhancements
	//============================================================================
	class GamepadIntegration
	{
	public:
		static GamepadIntegration& Get();

		// Lifecycle
		bool Initialize();
		void Shutdown();
		bool IsInitialized() const { return initialized_; }

		// Main update cycle (call from main loop)
		void Update(float delta_time);

		// HID packet handling
		void ProcessInputReport(const uint8_t* data, uint16_t len);
		void GenerateOutputReport(uint8_t* data, uint16_t& len);

		// State access
		GamepadEnhancedState& GetState() { return state_; }
		const GamepadEnhancedState& GetState() const { return state_; }

		// Enhancement #1: Direct GamepadCore library access
		IGamepadBase* GetGamepad() { return gamepad_.get(); }

		// Enhancement #4: Trigger control
		IGamepadTrigger* GetTriggerControl() { return gamepad_ ? gamepad_->GetIGamepadTrigger() : nullptr; }

		// Enhancement #1: Lightbar control (RGB LED)
		IGamepadLightbar* GetLightbarControl() { return gamepad_ ? gamepad_->GetIGamepadLightbar() : nullptr; }

		// Enhancement #5: Audio-to-haptics
		IGamepadHaptics* GetHapticsControl() { return gamepad_ ? gamepad_->GetIGamepadHaptics() : nullptr; }

		// Enhancement #2: Motion sensors
		IGamepadSensors* GetSensorControl() { return gamepad_ ? gamepad_->GetIGamepadSensors() : nullptr; }

		// Enhancement #3: Touchpad
		IGamepadTouch* GetTouchControl() { return gamepad_ ? gamepad_->GetIGamepadTouch() : nullptr; }

		// Rumble/vibration
		IGamepadRumbles* GetRumblesControl() { return gamepad_ ? gamepad_->GetIGamepadRumbles() : nullptr; }

		// Query capabilities
		bool HasMotionSensors() const;
		bool HasTouchpad() const;
		bool HasAdaptiveTriggers() const;
		bool HasLightbar() const;
		bool HasSpeaker() const;

	private:
		GamepadIntegration();

		std::unique_ptr<IGamepadBase> gamepad_;
		GamepadEnhancedState state_;
		bool initialized_;

		// Feature integration helpers
		void UpdateMotionFromSensors();
		void UpdateTouchpadFromDevice();
		void ApplyAdaptiveTriggers();
		void ProcessAudioToHaptics();
	};

} // namespace ds5

#endif // DS5_BRIDGE_GAMEPAD_INTEGRATION_H
