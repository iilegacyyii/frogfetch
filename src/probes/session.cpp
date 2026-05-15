#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_hostname()
  {
    DWORD byte_count = 0;
    ::GetComputerNameExA(ComputerNameDnsHostname, NULL, &byte_count);

    if (const auto error = ::GetLastError(); error != ERROR_MORE_DATA)
    {
      return std::unexpected{error};
    }
    std::string value(byte_count, '\0');

    if (!::GetComputerNameExA(ComputerNameDnsHostname, value.data(), &byte_count))
    {
      return std::unexpected{::GetLastError()};
    }

    value.resize(byte_count);
    return value;
  }

  [[nodiscard]] std::expected<std::string, DWORD> get_uptime()
  {
    const ULONGLONG uptime_ms = ::GetTickCount64();
    const ULONGLONG uptime_seconds = uptime_ms / 1000;

    const ULONGLONG days = uptime_seconds / (60 * 60 * 24);
    const ULONGLONG hours = (uptime_seconds / (60 * 60)) % 24;
    const ULONGLONG minutes = (uptime_seconds / 60) % 60;

    std::string result;
    if (days > 0)
    {
      result += std::format("{} day{}", days, days == 1 ? "" : "s");
    }
    if (hours > 0)
    {
      if (!result.empty()) result += " ";
      result += std::format("{} hour{}", hours, hours == 1 ? "" : "s");
    }
    if (minutes > 0 || result.empty())
    {
      if (!result.empty()) result += " ";
      result += std::format("{} minute{}", minutes, minutes == 1 ? "" : "s");
    }

    return result;
  }

  [[nodiscard]] std::expected<std::string, DWORD> get_username()
  {
    DWORD byte_count = 0;

    ::GetUserNameA(NULL, &byte_count);
    if (const auto error = ::GetLastError(); error != ERROR_INSUFFICIENT_BUFFER)
    {
      return std::unexpected{error};
    }
    std::string value(byte_count, '\0');

    if (!::GetUserNameA(value.data(), &byte_count))
    {
      return std::unexpected{::GetLastError()};
    }

    value.resize(byte_count -1);
    return value;
  }
} // end of probes namespace.


