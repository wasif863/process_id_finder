#include <iostream>
#include <windows.h>
#include <winternl.h>
using namespace std;

#define STATUS_INFO_LENGTH_MISMATCH ((NTSTATUS)0xc0000004)

int procname(const wchar_t *target) {
    auto hNtdll = GetModuleHandleW(L"ntdll.dll");

    auto NtQuerySystemInformation = (NTSTATUS(NTAPI *)(SYSTEM_INFORMATION_CLASS, PVOID, ULONG, PULONG))
        GetProcAddress(hNtdll, "NtQuerySystemInformation");

    if (!NtQuerySystemInformation)
        return 0;

    ULONG size = 0x10000;
    PVOID buf = nullptr;

    while (true) {
        buf = malloc(size);
        if (!buf)
            return 0;

        auto status = NtQuerySystemInformation(SystemProcessInformation, buf, size, &size);

        if (status == STATUS_INFO_LENGTH_MISMATCH) {
            free(buf);
            size = size * 2;
            continue;
        }
        if (!NT_SUCCESS(status)) {
            free(buf);
            return 0;
        }
        break;
    }

    auto spi = (PSYSTEM_PROCESS_INFORMATION)buf;

    while (true) {
        if (spi->ImageName.Buffer && _wcsicmp(spi->ImageName.Buffer, target) == 0) {
            int pid = (int)(ULONG_PTR)spi->UniqueProcessId;
            free(buf);
            return pid;
        }

        if (!spi->NextEntryOffset)
            break;

        spi = (PSYSTEM_PROCESS_INFORMATION)((BYTE *)spi + spi->NextEntryOffset);
    }

    free(buf);
    return 0;
}

int main() {
    int pid = procname(L"notepad.exe");
    if (pid) {
        wcout << L"PID: " << pid << endl;
    } else {
        wcout << L"Not found" << endl;
    }
    return 0;
}
