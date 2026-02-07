#include "Mem.h"

uintptr_t GetProcessID(const wchar_t* procName) {

	uintptr_t pid = 0;

	HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	if (hsnap != INVALID_HANDLE_VALUE) {

		PROCESSENTRY32W procEntry;
		procEntry.dwSize = sizeof(procEntry);

		if (Process32FirstW(hsnap, &procEntry)) {

			do {

				if (!_wcsicmp(procEntry.szExeFile, procName)) {

					pid = procEntry.th32ProcessID;
					break;

				}

			} while (Process32NextW(hsnap, &procEntry));

		}

	}

	CloseHandle(hsnap);
	return pid;

}

uintptr_t GetModuleBaseAddress(uintptr_t pid, const wchar_t* modname) {

	uintptr_t moduleaddress = 0;
	HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);

	if (hsnap != INVALID_HANDLE_VALUE) {

		MODULEENTRY32W modEntry;
		modEntry.dwSize = sizeof(modEntry);

		if (Module32FirstW(hsnap, &modEntry)) {

			do {

				if (!_wcsicmp(modEntry.szModule, modname)) {

					moduleaddress = (uintptr_t)modEntry.modBaseAddr;
					break;

				}


			} while (Module32NextW(hsnap, &modEntry));

		}


	}

	CloseHandle(hsnap);
	return moduleaddress;

}