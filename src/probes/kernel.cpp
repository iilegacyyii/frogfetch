#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_kernel()
  {
    constexpr const char* sub_key = "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";

    auto major_version = registry::read_registry_dword(HKEY_LOCAL_MACHINE, sub_key, "CurrentMajorVersionNumber");
    if (!major_version)
    {
      return std::unexpected{major_version.error()};
    }

    auto minor_version = registry::read_registry_dword(HKEY_LOCAL_MACHINE, sub_key, "CurrentMinorVersionNumber");
    if (!minor_version)
    {
      return std::unexpected{minor_version.error()};
    }

    auto current_build = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "CurrentBuild");
    if (!current_build)
    {
      return std::unexpected{current_build.error()};
    }

    auto ubr = registry::read_registry_dword(HKEY_LOCAL_MACHINE, sub_key, "UBR");
    if (!ubr)
    {
      return std::unexpected{ubr.error()};
    }

    return std::format("{}.{}.{}.{}", *major_version, *minor_version, *current_build, *ubr);
  }
} // end of probes namespace.
