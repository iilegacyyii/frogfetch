#include "../../inc/probes.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_os()
  {
    constexpr const char* sub_key = "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";

    auto product_name = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "ProductName");
    if (!product_name)
    {
      return std::unexpected{product_name.error()};
    }

    auto current_build = registry::read_registry_string(HKEY_LOCAL_MACHINE, sub_key, "CurrentBuild");
    if (!current_build)
    {
      return std::unexpected{current_build.error()};
    }

    // Windows 11 never bumped the version number. We have to do it ourselves.
    if (product_name->starts_with("Windows 10") && std::stoi(*current_build) >= 22000)
    {
      product_name->replace(8, 2, "11");
    }

    // Strip year if " LTSC YYYY " is present.
    if (const auto pos = product_name->find(" LTSC "); pos != std::string::npos)
    {
      product_name->erase(pos + 5, 5);
    }

    // Detect architecture
    SYSTEM_INFO sys_info{};
    ::GetNativeSystemInfo(&sys_info);
    const char* arch = (sys_info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64) ? "64-bit" : "32-bit";

    return std::format("{} [{}]", *product_name, arch);
  }
} // end of probes namespace.
