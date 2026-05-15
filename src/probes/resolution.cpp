#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_resolution()
  {
    std::vector<std::string> resolutions;
    DISPLAY_DEVICEA display_device{};
    display_device.cb = sizeof(display_device);

    for (DWORD device_num = 0; ::EnumDisplayDevicesA(nullptr, device_num, &display_device, 0); ++device_num)
    {
      // Only process active displays attached to the desktop
      if (!(display_device.StateFlags & DISPLAY_DEVICE_ACTIVE))
      {
        continue;
      }

      DEVMODEA dev_mode{};
      dev_mode.dmSize = sizeof(dev_mode);

      if (::EnumDisplaySettingsA(display_device.DeviceName, ENUM_CURRENT_SETTINGS, &dev_mode))
      {
        resolutions.push_back(std::format("{}x{}", dev_mode.dmPelsWidth, dev_mode.dmPelsHeight));
      }
    }

    if (resolutions.empty())
    {
      return std::unexpected{::GetLastError()};
    }

    std::string result;
    for (std::size_t i = 0; i < resolutions.size(); ++i)
    {
      if (i > 0)
      {
        result += ", ";
      }
      result += resolutions[i];
    }

    return result;
  }
} // end of probes namespace.
