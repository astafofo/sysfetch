#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winternl.h>

#include <iomanip>
#include <iostream>
#include <string>

using RtlGetVersionFunction = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);

std::wstring architecture(WORD value) {
    switch (value) {
        case IMAGE_FILE_MACHINE_AMD64: return L"x64 (AMD64)";
        case IMAGE_FILE_MACHINE_ARM64: return L"ARM64";
        case IMAGE_FILE_MACHINE_I386: return L"x86";
        case IMAGE_FILE_MACHINE_ARMNT: return L"ARM";
        default: return L"Unknown";
    }
}

std::wstring duration(ULONGLONG milliseconds) {
    const ULONGLONG seconds = milliseconds / 1000;
    const ULONGLONG days = seconds / 86400;
    const ULONGLONG hours = (seconds % 86400) / 3600;
    const ULONGLONG minutes = (seconds % 3600) / 60;
    return std::to_wstring(days) + L"d " + std::to_wstring(hours) + L"h " +
           std::to_wstring(minutes) + L"m";
}

void printMemory(const wchar_t* label, ULONGLONG bytes) {
    std::wcout << std::left << std::setw(22) << label
               << std::fixed << std::setprecision(2)
               << static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0) << L" GiB\n";
}

int main(int argc, char* argv[]) {
    bool noArt = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--no-art") noArt = true;
        else if (arg == "--help" || arg == "-h") {
            std::wcout << L"Usage: sysfetch [--no-art] [--help]\n"
                          L"Shows basic Windows system information; reads system APIs only.\n";
            return 0;
        } else {
            std::cerr << "sysfetch: unknown argument: " << arg << '\n';
            return 2;
        }
    }

    OSVERSIONINFOEXW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    const auto ntdll = GetModuleHandleW(L"ntdll.dll");
    const auto getVersion = ntdll ? reinterpret_cast<RtlGetVersionFunction>(
        GetProcAddress(ntdll, "RtlGetVersion")) : nullptr;
    if (!getVersion || getVersion(reinterpret_cast<PRTL_OSVERSIONINFOW>(&version)) != 0) {
        std::wcerr << L"sysfetch: unable to read Windows version information\n";
        return 1;
    }

    SYSTEM_INFO system{};
    GetNativeSystemInfo(&system);
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (!GlobalMemoryStatusEx(&memory)) {
        std::wcerr << L"sysfetch: unable to read memory information (error "
                   << GetLastError() << L")\n";
        return 1;
    }
    wchar_t computer[MAX_COMPUTERNAME_LENGTH + 1]{};
    DWORD computerLength = MAX_COMPUTERNAME_LENGTH + 1;
    if (!GetComputerNameW(computer, &computerLength)) {
        std::wcerr << L"sysfetch: unable to read computer name (error "
                   << GetLastError() << L")\n";
        return 1;
    }

    if (!noArt) std::wcout << L"  .--.   sysfetch\n (    )  Windows system summary\n  `--'   ----------------------\n\n";
    std::wcout << L"  " << computer << L"\n\n";
    std::wcout << std::left << std::setw(22) << L"Operating system"
               << L"Windows " << version.dwMajorVersion << L'.' << version.dwMinorVersion
               << L" (build " << version.dwBuildNumber << L")\n";
    std::wcout << std::left << std::setw(22) << L"Architecture" << architecture(system.wProcessorArchitecture) << L'\n';
    std::wcout << std::left << std::setw(22) << L"Logical processors" << system.dwNumberOfProcessors << L'\n';
    printMemory(L"Physical memory", memory.ullTotalPhys);
    printMemory(L"Available memory", memory.ullAvailPhys);
    std::wcout << std::left << std::setw(22) << L"System uptime" << duration(GetTickCount64()) << L'\n';
    return 0;
}
