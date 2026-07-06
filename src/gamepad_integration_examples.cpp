//
// Example: Using GamepadCore Library with Pico2W DS5 Bridge
// This shows how to integrate the 5 enhancements into your firmware
//

#include "GCore/Interfaces/Segregations/IGamepadBase.h"
#include "GCore/Interfaces/Segregations/IGamepadHaptics.h"
#include "GCore/Interfaces/Segregations/IGamepadLightbar.h"
#include "GCore/Interfaces/Segregations/IGamepadSensors.h"
#include "GCore/Interfaces/Segregations/IGamepadTrigger.h"
#include "gamepad_integration.h"

namespace ds5
{
	namespace examples
	{

		//============================================================================
		// ENHANCEMENT #2: Motion Sensors Example
		// Read 6-axis gyroscope and accelerometer data
		//============================================================================
		void Example_MotionSensors()
		{
			auto& integration = GamepadIntegration::Get();

			if (!integration.HasMotionSensors())
			{
				printf("Device does not support motion sensors\n");
				return;
			}

			auto sensors = integration.GetSensorControl();
			if (!sensors)
			{
				return;
			}

			// Get gyroscope data (degrees/second)
			auto gyro = sensors->GetGyroscope();
			printf("Gyro: X=%.2f, Y=%.2f, Z=%.2f deg/s\n", gyro.X, gyro.Y, gyro.Z);

			// Get accelerometer data (G units)
			auto accel = sensors->GetAccelerator();
			printf("Accel: X=%.2f, Y=%.2f, Z=%.2f G\n", accel.X, accel.Y, accel.Z);

			// Use data for motion control, orientation tracking, gesture recognition, etc.
		}

		//============================================================================
		// ENHANCEMENT #3: Touchpad Multi-Touch Example
		// Read up to 2 simultaneous touch fingers with coordinates
		//============================================================================
		void Example_Touchpad()
		{
			auto& integration = GamepadIntegration::Get();

			if (!integration.HasTouchpad())
			{
				printf("Device does not support touchpad\n");
				return;
			}

			auto touch = integration.GetTouchControl();
			if (!touch)
			{
				return;
			}

			// Get touchpad data
			auto touchpad_data = touch->GetTouchpadData();
			if (!touchpad_data)
			{
				return;
			}

			printf("Touchpad - Active fingers: %d\n", touchpad_data->GetActiveFingersCount());

			// Example: Detect swipes, pinches, or other multi-touch gestures
			// This enables advanced input handling beyond simple button presses
		}

		//============================================================================
		// ENHANCEMENT #4: Adaptive Triggers Example
		// Set different trigger effects: weapon, resistance, bow, etc.
		//============================================================================
		void Example_AdaptiveTriggers()
		{
			auto& integration = GamepadIntegration::Get();

			if (!integration.HasAdaptiveTriggers())
			{
				printf("Device does not support adaptive triggers\n");
				return;
			}

			auto triggers = integration.GetTriggerControl();
			if (!triggers)
			{
				return;
			}

			// Example 1: Set GameCube-style snap on right trigger (weapon effect)
			printf("Setting R2 to GameCube weapon snap mode\n");
			triggers->SetGameCube(EDSGamepadHand::Right);

			// Example 2: Set resistance effect on left trigger
			printf("Setting L2 to resistance mode\n");
			triggers->SetResistance(
			    50,  // Start zone (0-255)
			    200, // Strength (0-255)
			    EDSGamepadHand::Left);

			// Example 3: Custom trigger configuration (advanced)
			std::vector<uint8_t> custom_bytes = {0x05, 0x64, 0xFF, 0x00};
			triggers->SetCustomTrigger(EDSGamepadHand::Left, custom_bytes);
		}

		//============================================================================
		// ENHANCEMENT #1+#4: RGB Lightbar Control Example
		// Set controller LED color with full RGB control
		//============================================================================
		void Example_Lightbar()
		{
			auto& integration = GamepadIntegration::Get();

			if (!integration.HasLightbar())
			{
				printf("Device does not support lightbar\n");
				return;
			}

			auto lightbar = integration.GetLightbarControl();
			if (!lightbar)
			{
				return;
			}

			// Set lightbar to red
			DSCoreTypes::FDSColor red{255, 0, 0, 255};
			lightbar->SetLightbar(red);
			printf("Lightbar set to RED\n");

			// Set to blue
			DSCoreTypes::FDSColor blue{0, 0, 255, 255};
			lightbar->SetLightbar(blue);
			printf("Lightbar set to BLUE\n");

			// Use for game state feedback, player identification, status indicators, etc.
		}

		//============================================================================
		// ENHANCEMENT #5: Audio-to-Haptics Pipeline Example
		// Convert audio data to haptic feedback for immersive effects
		//============================================================================
		void Example_AudioToHaptics()
		{
			auto& integration = GamepadIntegration::Get();

			auto haptics = integration.GetHapticsControl();
			if (!haptics)
			{
				return;
			}

			// Example: Send audio buffer to haptics processor
			// This converts audio frequencies to vibration motor patterns
			std::vector<uint8_t> audio_sample(256);
			// ... fill audio_sample with game audio data ...

			// Update haptics with audio data
			haptics->AudioHapticUpdate(audio_sample);

			// Or use float audio data
			std::vector<float> audio_float_sample(256);
			// ... fill audio_float_sample ...
			haptics->AudioHapticUpdate(audio_float_sample);

			// This creates immersive haptic feedback based on game sounds:
			// - Explosions → rumble patterns
			// - Footsteps → rhythmic patterns
			// - Music → frequency-matched vibrations
		}

		//============================================================================
		// ENHANCEMENT #1: Multi-Controller Support Example (Future)
		// The GamepadCore library is designed for multiple controllers
		//============================================================================
		void Example_MultiController()
		{
			auto& integration = GamepadIntegration::Get();

			// The GamepadCore library uses a device registry for multi-controller support
			// In current Pico implementation, we have one DualSense controller
			// But the architecture allows for:
			// - Multiple DualSense controllers via Bluetooth
			// - DualShock 4 support (PS4 controller)
			// - Dynamic connection/disconnection handling

			printf("Current controller connected: %s\n",
			       integration.GetState().is_connected ? "YES" : "NO");
		}

		//============================================================================
		// COMPLETE INTEGRATION EXAMPLE
		// Shows full feature usage in a game loop context
		//============================================================================
		void CompleteIntegrationExample()
		{
			auto& integration = GamepadIntegration::Get();

			// Initialize
			if (!integration.Initialize())
			{
				printf("Failed to initialize GamepadCore\n");
				return;
			}

			printf("=== GamepadCore Integration Example ===\n");
			printf("Features Available:\n");
			printf("  - Motion Sensors: %s\n", integration.HasMotionSensors() ? "YES" : "NO");
			printf("  - Touchpad: %s\n", integration.HasTouchpad() ? "YES" : "NO");
			printf("  - Adaptive Triggers: %s\n", integration.HasAdaptiveTriggers() ? "YES" : "NO");
			printf("  - Lightbar: %s\n", integration.HasLightbar() ? "YES" : "NO");
			printf("  - Speaker: %s\n", integration.HasSpeaker() ? "YES" : "NO");

			// Main game loop
			while (integration.GetState().is_connected)
			{
				// Update from device
				integration.Update(0.016f); // 60 FPS

				auto& state = integration.GetState();

				// Example game logic
				if (state.buttons.square)
				{
					// Enhancement #4: Trigger effect on button press
					auto triggers = integration.GetTriggerControl();
					if (triggers)
					{
						triggers->SetGameCube(EDSGamepadHand::Right);
					}
				}

				if (state.buttons.triangle)
				{
					// Enhancement #1: Change lightbar color
					auto lightbar = integration.GetLightbarControl();
					if (lightbar)
					{
						DSCoreTypes::FDSColor green{0, 255, 0, 255};
						lightbar->SetLightbar(green);
					}
				}

				// Enhancement #2: Use motion data for aiming/control
				printf("Motion Magnitude: %.3f G\n", state.motion.magnitude);

				// Enhancement #5: Haptics from game audio/events
				auto haptics = integration.GetHapticsControl();
				if (haptics)
				{
					// Send haptic patterns based on game events
				}

				// Rumble control
				auto rumbles = integration.GetRumblesControl();
				if (rumbles && state.buttons.cross)
				{
					rumbles->SetRumble(255, 128); // Strong left, medium right
				}
			}

			// Cleanup
			integration.Shutdown();
		}

	} // namespace examples
} // namespace ds5
