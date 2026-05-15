#pragma once
#include <expected>
#include <format>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "registry.hpp"

namespace probes
{
  [[nodiscard]] std::expected<std::string, DWORD> get_cpu();
  [[nodiscard]] std::expected<std::string, DWORD> get_gpu();
  [[nodiscard]] std::expected<std::string, DWORD> get_hostname();
  [[nodiscard]] std::expected<std::string, DWORD> get_kernel();
  [[nodiscard]] std::expected<std::string, DWORD> get_memory();
  [[nodiscard]] std::expected<std::string, DWORD> get_motherboard();
  [[nodiscard]] std::expected<std::string, DWORD> get_os();
  [[nodiscard]] std::expected<std::string, DWORD> get_resolution();
  [[nodiscard]] std::expected<std::string, DWORD> get_terminal();
  [[nodiscard]] std::expected<std::string, DWORD> get_uptime();
  [[nodiscard]] std::expected<std::string, DWORD> get_username();
} // end of probes namespace.
