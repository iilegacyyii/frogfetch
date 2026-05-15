#include "../../inc/probes.hpp"
#include <tlhelp32.h>

namespace probes
{
  static std::expected<DWORD, DWORD> get_parent_pid(HANDLE snapshot, DWORD pid)
  {
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);

    if (::Process32First(snapshot, &pe))
    {
      do
      {
        if (pe.th32ProcessID == pid)
        {
          return pe.th32ParentProcessID;
        }
      } while (::Process32Next(snapshot, &pe));
    }

    return std::unexpected{ERROR_NOT_FOUND};
  }

  static std::expected<std::string, DWORD> get_process_name(HANDLE snapshot, DWORD pid)
  {
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);

    if (::Process32First(snapshot, &pe))
    {
      do
      {
        if (pe.th32ProcessID == pid)
        {
          return std::string{pe.szExeFile};
        }
      } while (::Process32Next(snapshot, &pe));
    }

    return std::unexpected{ERROR_NOT_FOUND};
  }

  [[nodiscard]] std::expected<std::string, DWORD> get_terminal()
  {
    static const std::unordered_set<std::string> shells = {
      "powershell.exe", "pwsh.exe", "cmd.exe", "bash.exe",
      "zsh.exe", "sh.exe", "fish.exe", "nu.exe"
    };

    static const std::unordered_map<std::string, std::string> terminal_names = {
      {"explorer.exe", "Windows Console"},
      {"conhost.exe", "Windows Console"},
      {"WindowsTerminal.exe", "Windows Terminal"},
      {"Console.exe", "Console2/Z"},
      {"ConEmuC64.exe", "ConEmu"},
      {"Code.exe", "Visual Studio Code"}
    };

    HANDLE snapshot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
      return std::unexpected{::GetLastError()};
    }

    DWORD current_pid = ::GetCurrentProcessId();

    while (true)
    {
      auto parent_result = get_parent_pid(snapshot, current_pid);
      if (!parent_result)
      {
        ::CloseHandle(snapshot);
        return std::unexpected{parent_result.error()};
      }

      DWORD parent_pid = parent_result.value();
      if (parent_pid == 0 || parent_pid == current_pid)
      {
        ::CloseHandle(snapshot);
        return std::unexpected{ERROR_NOT_FOUND};
      }

      current_pid = parent_pid;

      auto name_result = get_process_name(snapshot, current_pid);
      if (!name_result)
      {
        ::CloseHandle(snapshot);
        return std::unexpected{name_result.error()};
      }

      std::string process_name = name_result.value();

      if (shells.contains(process_name))
      {
        continue;
      }

      ::CloseHandle(snapshot);

      if (auto it = terminal_names.find(process_name); it != terminal_names.end())
      {
        return it->second;
      }

      if (process_name.ends_with(".exe"))
      {
        process_name.erase(process_name.size() - 4);
      }
      return process_name;
    }
  }
} // end of probes namespace.
