#pragma once
#include <expected>
#include <string>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace registry
{
  [[nodiscard]] std::expected<DWORD, LSTATUS> read_registry_dword(HKEY root, const char* sub_key, const char* value_name);
  [[nodiscard]] std::expected<std::string, LSTATUS> read_registry_string(HKEY root, const char* sub_key, const char* value_name);
} // end of registry namespace.
