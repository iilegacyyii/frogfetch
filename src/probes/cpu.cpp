#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_cpu()
  {
    constexpr const char* sub_key = "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0";
    auto result = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "ProcessorNameString");
    if (!result.has_value())
    {
      return std::unexpected{::GetLastError()};
    }
    return std::move(result).value();
  }
} // end of probes namespace.
