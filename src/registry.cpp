#include "registry.hpp"

namespace registry
{
  [[nodiscard]] std::expected<DWORD, LSTATUS> read_registry_dword(HKEY root, const char* sub_key, const char* value_name)
  {
    DWORD value = 0;
    DWORD byte_count = sizeof(value);
    if (const auto status = ::RegGetValueA(
          root,
          sub_key,
          value_name,
          RRF_RT_REG_DWORD,
          nullptr,
          nullptr,
          &byte_count);
        status != ERROR_SUCCESS)
    {
      return std::unexpected{status};
    }

    if (const auto status = ::RegGetValueA(
          root,
          sub_key,
          value_name,
          RRF_RT_REG_DWORD,
          nullptr,
          &value,
          &byte_count);
        status != ERROR_SUCCESS)
    {
      return std::unexpected{status};
    }

    return value;
  }

  [[nodiscard]] std::expected<std::string, LSTATUS> read_registry_string(HKEY root, const char* sub_key, const char* value_name)
  {
    DWORD byte_count = 0;
    if (const auto status = ::RegGetValueA(
          root,
          sub_key,
          value_name,
          RRF_RT_REG_SZ,
          nullptr,
          nullptr,
          &byte_count);
        status != ERROR_SUCCESS)
    {
      return std::unexpected{status};
    }

    std::string value(byte_count, '\0');

    if (const auto status = ::RegGetValueA(
          root,
          sub_key,
          value_name,
          RRF_RT_REG_SZ,
          nullptr,
          value.data(),
          &byte_count);
        status != ERROR_SUCCESS)
    {
      return std::unexpected{status};
    }

    if (!value.empty() && value.back() == '\0')
    {
      value.pop_back();
    }

    return value;
  }
} // end of registry namespace.
