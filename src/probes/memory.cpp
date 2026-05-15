#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_memory()
  {
    MEMORYSTATUSEX mem_status{};
    mem_status.dwLength = sizeof(mem_status);

    if (!::GlobalMemoryStatusEx(&mem_status))
    {
      return std::unexpected{::GetLastError()};
    }

    constexpr double bytes_to_gib = 1024.0 * 1024.0 * 1024.0;
    const double total_gib = static_cast<double>(mem_status.ullTotalPhys) / bytes_to_gib;
    const double available_gib = static_cast<double>(mem_status.ullAvailPhys) / bytes_to_gib;
    const double used_gib = total_gib - available_gib;
    const int percentage = static_cast<int>(mem_status.dwMemoryLoad);

    return std::format("{:.2f} GiB / {:.2f} GiB ({}%)", used_gib, total_gib, percentage);
  }
} // end of probes namespace.
