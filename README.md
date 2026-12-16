# sysfetch

A minimal Windows command-line system summary showing OS build, native CPU architecture, processor count, memory, uptime, and computer name.

## Features

- Native Windows version and architecture information
- Physical and available memory
- System uptime and logical processor count
- Optional compact ASCII branding
- Reads Windows APIs only; no telemetry or system changes

## Requirements

Windows 10 or newer, a C++17 compiler, and CMake 3.16 or newer.

## Installation

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Usage

```powershell
.\build\Release\sysfetch.exe
.\build\Release\sysfetch.exe --no-art
.\build\Release\sysfetch.exe --help
```

## Migration note

This replaces the previous `Softwares` project with a read-only Windows system information utility. Existing commits remain in history. Historical release assets are unchanged and require separate review before use.

## Author

Astafofo — [GitHub](https://github.com/astafofo) · [Website](https://astafofo-site.vercel.app)
