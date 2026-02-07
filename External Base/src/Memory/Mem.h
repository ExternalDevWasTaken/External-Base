#pragma once
#include "../includes.h"

uintptr_t GetProcessID(const wchar_t* procName);

uintptr_t GetModuleBaseAddress(uintptr_t pid, const wchar_t* modname);

template <typename T> T read(HANDLE handle, uintptr_t address)
{

	T out{};
	ReadProcessMemory(handle, reinterpret_cast<LPCVOID>(address), &out, sizeof(T), nullptr);
	return out;

}

template <typename T> bool write(HANDLE handle, uintptr_t address, const T& value)
{

	return WriteProcessMemory(handle, reinterpret_cast<LPVOID>(address), &value, sizeof(T), nullptr);

}