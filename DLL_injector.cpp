#include <Windows.h>
#include <tlhelp32.h>
#include <cstdio>

int main(int argc, char** argv) {
	
	const char* dll_path = "C:\\Users\\frank\\source\\repos\\Change2ndPlayerGold\\Debug\\Change2ndPlayerGold.dll";
	DWORD exitCode;
	HANDLE snapshot = 0;
	PROCESSENTRY32 pe32 = { 0 };
	PROCESSENTRY32 my_process;

	pe32.dwSize = sizeof(PROCESSENTRY32);
	snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	Process32First(snapshot, &pe32);

	do {
		if (wcscmp(pe32.szExeFile, L"wesnoth.exe") == 0) {
			
			printf("Process found\n");

			HANDLE process = OpenProcess(PROCESS_ALL_ACCESS, true, pe32.th32ProcessID);

			void* lpBaseAddress = VirtualAllocEx(process, NULL, strlen(dll_path) + 1, MEM_COMMIT, PAGE_READWRITE);

			WriteProcessMemory(process, lpBaseAddress, dll_path, strlen(dll_path) + 1, NULL);
	
			HMODULE kernel32base = GetModuleHandle(L"kernel32.dll");

			FARPROC loadLibrarybase = GetProcAddress(kernel32base, "LoadLibraryA");

			/*Thanks to LoadLibraryA it is possible to load the DLL in the process when program 
			is already running*/

			HANDLE thread = CreateRemoteThread(process, NULL, 0, (LPTHREAD_START_ROUTINE)loadLibrarybase, lpBaseAddress, 0, NULL);

			WaitForSingleObject(thread, INFINITE);

			GetExitCodeThread(thread, &exitCode);

			/*The return address of the DLL should not be 0, but it must be an address where the DLL is loaded*/
			printf("DLL terminated with signal: 0x%x\n", exitCode);

			VirtualFreeEx(process, lpBaseAddress, 0, MEM_RELEASE);
			CloseHandle(thread);
			CloseHandle(process);
			break;
		}

	} while (Process32Next(snapshot, &pe32));

	CloseHandle(snapshot);

	return 0;
}