//
// Pico2W Platform Hardware Implementation for GamepadCore
// Implements IPlatformHardware interface for Pico environment
//

#ifndef DS5_BRIDGE_PICO_PLATFORM_H
#define DS5_BRIDGE_PICO_PLATFORM_H

#include "GCore/Interfaces/IPlatformHardware.h"
#include <memory>
#include <vector>

namespace ds5
{
	namespace pico
	{

		//============================================================================
		// Pico2W Platform Hardware Implementation
		//============================================================================
		class PicoPlatformHardware : public IPlatformHardwareInfo
		{
		public:
			PicoPlatformHardware();
			~PicoPlatformHardware() override;

			// Platform identification
			const char* GetPlatformName() const override;
			EPlatformType GetPlatformType() const override;

			// Device enumeration (Bluetooth HID devices on Pico)
			bool EnumerateDevices(std::vector<FDeviceInfo>& OutDevices) override;

			// Device communication
			bool OpenDevice(const FDeviceInfo& DeviceInfo, FDeviceHandle& OutHandle) override;
			bool CloseDevice(FDeviceHandle Handle) override;

			// HID read/write
			bool ReadHID(FDeviceHandle Handle, uint8_t* Buffer, uint32_t& BytesRead, uint32_t TimeoutMs) override;
			bool WriteHID(FDeviceHandle Handle, const uint8_t* Buffer, uint32_t BytesToWrite, uint32_t TimeoutMs) override;

			// Feature reports
			bool GetFeatureReport(FDeviceHandle Handle, uint8_t ReportID, uint8_t* Buffer, uint32_t& BufferSize) override;
			bool SetFeatureReport(FDeviceHandle Handle, const uint8_t* Buffer, uint32_t BufferSize) override;

		private:
			// Pico-specific state
			struct PicoDeviceHandle
			{
				uint8_t device_id;
				bool is_open;
			};

			std::vector<PicoDeviceHandle> open_handles_;
		};

	} // namespace pico
} // namespace ds5

#endif // DS5_BRIDGE_PICO_PLATFORM_H
