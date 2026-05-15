# frogfetch

`frogfetch` is a tiny neofetch-style tool for windows, written in C++23.

Comes with a frog 🐸

## Building

Requires `x86_64-w64-mingw32-g++` (mingw-w64) with C++23 support.

```
./build.ps1
```

Or `make` yourself:

```
make -j release
```

Output binary is `frogfetch.exe` in the repo root.

## Probes

Info is pulled from the windows registry and a handful of WIN32 APIs. Currently:

- cpu, gpu, memory, motherboard
- os, kernel, uptime
- terminal, resolution
- username, hostname

Adding a new one is just a `src/probes/<thing>.cpp` + an entry in `inc/probes.hpp` + a line in `main.cpp`.

## status

For fun project, expect rough edges. PRs welcome :)
