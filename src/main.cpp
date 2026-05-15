#include <print>
#include "probes.hpp"

namespace colours
{
  constexpr const char* GREEN = "\x1b[32m";
  constexpr const char* WHITE = "\x1b[37m";
  constexpr const char* RESET = "\x1b[0m";
}

using probe_t = std::expected<std::string, DWORD>(*)();

std::string call_probe(probe_t probe)
{
  auto result = probe();
  if (!result.has_value())
  {
    std::println(stderr, "Probe failed");
    exit(1);
  }
  return std::move(result).value();
}

int main()
{
  auto cpu = call_probe(probes::get_cpu);
  auto gpu = call_probe(probes::get_gpu);
  auto hostname = call_probe(probes::get_hostname);
  auto kernel = call_probe(probes::get_kernel);
  auto memory = call_probe(probes::get_memory);
  auto motherboard = call_probe(probes::get_motherboard);
  auto os = call_probe(probes::get_os);
  auto resolution = call_probe(probes::get_resolution);
  auto terminal = call_probe(probes::get_terminal);
  auto uptime = call_probe(probes::get_uptime);
  auto username = call_probe(probes::get_username);

  const std::vector<std::string> ascii_art = {
    std::format("{}    _    _     {}", colours::GREEN, colours::RESET),
    std::format("{}   ({}o{})--({}o{})    {}", colours::GREEN, colours::WHITE, colours::GREEN, colours::WHITE, colours::GREEN, colours::RESET),
    std::format("{}  /.______.\\   {}", colours::GREEN, colours::RESET),
    std::format("{}  \\________/   {}", colours::GREEN, colours::RESET),
    std::format("{} ./        \\.  {}", colours::GREEN, colours::RESET),
    std::format("{}( .        , ) {}", colours::GREEN, colours::RESET),
    std::format("{} \\ \\_\\\\//_/ /  {}", colours::GREEN, colours::RESET),
    std::format("{}  ~~  ~~  ~~   {}", colours::GREEN, colours::RESET)
  };

  const std::size_t line_length = username.size() + hostname.size() + 1;
  const std::vector<std::string> info_lines = {
    std::format("{}{}{}@{}{}{}", colours::GREEN, username, colours::RESET, colours::GREEN, hostname, colours::RESET),
    std::string(line_length, '-'),
    std::format("{}OS:{} {}", colours::GREEN, colours::RESET, os),
    std::format("{}Kernel:{} {}", colours::GREEN, colours::RESET, kernel),
    std::format("{}Uptime:{} {}", colours::GREEN, colours::RESET, uptime),
    std::format("{}Terminal:{} {}", colours::GREEN, colours::RESET, terminal),
    std::format("{}CPU:{} {}", colours::GREEN, colours::RESET, cpu),
    std::format("{}GPU:{} {}", colours::GREEN, colours::RESET, gpu),
    std::format("{}Resolution:{} {}", colours::GREEN, colours::RESET, resolution),
    std::format("{}Memory:{} {}", colours::GREEN, colours::RESET, memory),
    std::format("{}Motherboard:{} {}", colours::GREEN, colours::RESET, motherboard)
  };

  constexpr std::size_t art_width = 15;
  const std::size_t max_lines = std::max(ascii_art.size(), info_lines.size());
  const std::string empty_art = std::string(art_width, ' ');

  for (std::size_t i = 0; i < max_lines; ++i)
  {
    const std::string& art = i < ascii_art.size() ? ascii_art[i] : empty_art;
    const std::string& info = i < info_lines.size() ? info_lines[i] : "";
    std::println("{}  {}", art, info);
  }

  return 0;
}
