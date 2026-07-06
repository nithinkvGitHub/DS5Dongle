//
// GamepadCore Integration Implementation
// Bridges Pico2W DS5 bridge with GamepadCore library features
//

#include "gamepad_integration.h"
#include "GCore/Interfaces/IPlatformHardware.h"
#include <cstring>

namespace ds5
{

	GamepadIntegration& GamepadIntegration::Get()
	{
		static GamepadIntegration instance;
		return instance;
	}

	GamepadIntegration::GamepadIntegration()
	    : gamepad_(nullptr)
	    , initialized_(false)
	{
		memset(&state_, 0, sizeof(state_));
	}

	bool GamepadIntegration::Initialize()
	{
		if (initialized_)
		{
			return true;
		}

		// GamepadCore expects platform hardware interface to be pre-initialized
		// This is handled by the Pico-specific platform layer

		// Create device context for DualSense
		FDeviceContext context;
		context.ControllerType = EDSController::DS5; // DualSense (PS5)
		context.ConnectionType = EDSConnectionType::Bluetooth;

		// Attempt to initialize (in real scenario, this would query HID devices)
		// For Pico2W, the actual device will be already connected via Bluetooth
		if (gamepad_ && gamepad_->Initialize(context))
		{
			initialized_ = true;
			return true;
		}

		return false;
	}

	void GamepadIntegration::Shutdown()
	{
		if (gamepad_)
		{
			gamepad_->ShutdownLibrary();
		}
		gamepad_.reset();
		initialized_ = false;
	}

	void GamepadIntegration::Update(float delta_time)
	{
		if (!gamepad_ || !gamepad_->IsConnected())
		{
			state_.is_connected = false;
			return;
		}

		// Update input state from device
		gamepad_->UpdateInput(delta_time);

		// Read all features
		auto context = gamepad_->GetMutableDeviceContext();
		if (!context)
		{
			return;
		}

		auto input_state = context->GetInputState();

		// Map buttons to our state
		state_.buttons.cross = input_state.Cross;
		state_.buttons.circle = input_state.Circle;
		state_.buttons.square = input_state.Square;
		state_.buttons.triangle = input_state.Triangle;

		state_.buttons.dpad_up = input_state.DPadUp;
		state_.buttons.dpad_down = input_state.DPadDown;
		state_.buttons.dpad_left = input_state.DPadLeft;
		state_.buttons.dpad_right = input_state.DPadRight;

		state_.buttons.l1 = input_state.L1;
		state_.buttons.r1 = input_state.R1;
		state_.buttons.l3 = input_state.L3;
		state_.buttons.r3 = input_state.R3;

		state_.buttons.create = input_state.Create;
		state_.buttons.options = input_state.Options;
		state_.buttons.ps_button = input_state.PSButton;
		state_.buttons.touchpad_click = input_state.TouchpadClick;

		// Analog sticks
		state_.analog.stick_left_x = input_state.LeftStick.X;
		state_.analog.stick_left_y = input_state.LeftStick.Y;
		state_.analog.stick_right_x = input_state.RightStick.X;
		state_.analog.stick_right_y = input_state.RightStick.Y;

		// Triggers
		state_.analog.trigger_l2 = input_state.TriggerLeft / 255.0f;
		state_.analog.trigger_r2 = input_state.TriggerRight / 255.0f;

		// Connection & battery
		state_.is_connected = gamepad_->IsConnected();
		state_.battery_level = input_state.BatteryLevel;
		state_.is_charging = input_state.IsCharging;

		// Enhancement #2: Update motion sensors
		UpdateMotionFromSensors();

		// Enhancement #3: Update touchpad
		UpdateTouchpadFromDevice();

		// Enhancement #4: Apply adaptive triggers
		ApplyAdaptiveTriggers();

		// Enhancement #5: Process audio-to-haptics
		ProcessAudioToHaptics();

		// Apply output changes to device
		gamepad_->UpdateOutput();
	}

	void GamepadIntegration::ProcessInputReport(const uint8_t* data, uint16_t len)
	{
		if (!gamepad_ || !data)
		{
			return;
		}

		// The GamepadCore library handles HID parsing internally via UpdateInput()
		// This method would be called from Bluetooth HID layer to feed raw reports
	}

	void GamepadIntegration::GenerateOutputReport(uint8_t* data, uint16_t& len)
	{
		if (!gamepad_ || !data)
		{
			return;
		}

		// Generate DualSense output report
		// The GamepadCore library maintains output state that we can serialize here
		len = 0; // Will be set by library
	}

	void GamepadIntegration::UpdateMotionFromSensors()
	{
		if (!gamepad_)
		{
			return;
		}

		auto sensors = gamepad_->GetIGamepadSensors();
		if (!sensors)
		{
			return;
		}

		// Read gyroscope (degrees/second)
		auto gyro = sensors->GetGyroscope();
		state_.motion.gyroscope.x = gyro.X;
		state_.motion.gyroscope.y = gyro.Y;
		state_.motion.gyroscope.z = gyro.Z;

		// Read accelerometer (G units)
		auto accel = sensors->GetAccelerator();
		state_.motion.accelerometer.x = accel.X;
		state_.motion.accelerometer.y = accel.Y;
		state_.motion.accelerometer.z = accel.Z;

		// Calculate magnitude
		state_.motion.magnitude = sqrt(accel.X * accel.X +
		                               accel.Y * accel.Y +
		                               accel.Z * accel.Z);
	}

	void GamepadIntegration::UpdateTouchpadFromDevice()
	{
		if (!gamepad_)
		{
			return;
		}

		auto touch = gamepad_->GetIGamepadTouch();
		if (!touch)
		{
			return;
		}

		// Enhancement #3: Get multi-touch data
		// Up to 2 fingers with coordinates
		auto touchpad_data = touch->GetTouchpadData();
		if (!touchpad_data)
		{
			return;
		}

		state_.touchpad.active_finger_count = 0;
		// Parse touchpad fingers from library data structure
		// This depends on the exact structure returned by the library
	}

	void GamepadIntegration::ApplyAdaptiveTriggers()
	{
		if (!gamepad_)
		{
			return;
		}

		auto triggers = gamepad_->GetIGamepadTrigger();
		if (!triggers)
		{
			return;
		}

		// Enhancement #4: Set adaptive trigger modes
		// Example: Apply weapon effect on R2
		if (state_.trigger_r2.mode != 0)
		{
			if (state_.trigger_r2.mode == 0x01)
			{
				// Weapon mode (GameCube-style snap)
				triggers->SetGameCube(EDSGamepadHand::Right);
			}
			else if (state_.trigger_r2.mode == 0x02)
			{
				// Resistance mode
				triggers->SetResistance(state_.trigger_r2.start_zone,
				                        state_.trigger_r2.effect_strength,
				                        EDSGamepadHand::Right);
			}
		}
	}

	void GamepadIntegration::ProcessAudioToHaptics()
	{
		if (!gamepad_)
		{
			return;
		}

		auto haptics = gamepad_->GetIGamepadHaptics();
		if (!haptics)
		{
			return;
		}

		// Enhancement #5: Process audio buffer to haptics
		if (state_.audio_haptics.is_active && !state_.audio_haptics.audio_buffer.empty())
		{
			// Send audio data to haptics processor
			haptics->AudioHapticUpdate(state_.audio_haptics.audio_buffer);
		}
	}

	bool GamepadIntegration::HasMotionSensors() const
	{
		return gamepad_ && gamepad_->GetIGamepadSensors() != nullptr;
	}

	bool GamepadIntegration::HasTouchpad() const
	{
		return gamepad_ && gamepad_->GetIGamepadTouch() != nullptr;
	}

	bool GamepadIntegration::HasAdaptiveTriggers() const
	{
		return gamepad_ && gamepad_->GetIGamepadTrigger() != nullptr;
	}

	bool GamepadIntegration::HasLightbar() const
	{
		return gamepad_ && gamepad_->GetIGamepadLightbar() != nullptr;
	}

	bool GamepadIntegration::HasSpeaker() const
	{
		// DualSense always has a speaker
		return gamepad_ != nullptr;
	}

} // namespace ds5
