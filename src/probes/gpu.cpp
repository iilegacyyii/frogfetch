#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_gpu()
  {
    constexpr const char* sub_key = "SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}\\0000";
    auto result = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "DriverDesc");
    if (!result.has_value())
    {
      return std::unexpected{::GetLastError()};
    }
    return std::move(result).value();
  }
} // end of probes namespace.
