#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_motherboard()
  {
    std::string motherboard;

    const char* sub_key = "HARDWARE\\DESCRIPTION\\System\\BIOS";
    auto result = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "BaseBoardManufacturer");
    if (!result)
    {
      return std::unexpected{result.error()};
    }
    motherboard += result.value();

    result = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "BaseBoardProduct");
    if (!result)
    {
      return std::unexpected{result.error()};
    }
    motherboard += " " + result.value();

    return motherboard;
  }
} // end of probes namespace.
