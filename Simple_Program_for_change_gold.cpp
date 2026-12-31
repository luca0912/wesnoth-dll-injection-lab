#include <Windows.h>

int main(int argc, char** argv) {

	HWND wesnotch_window = FindWindow(NULL, L"The Battle for Wesnoth - 1.14.9");

	DWORD process_id = 0;
	GetWindowThreadProcessId(wesnotch_window, &process_id);

	HANDLE wesnotch_process = OpenProcess(PROCESS_ALL_ACCESS, true, process_id);


	DWORD gold_value = 0;
	SIZE_T bytes_read = 0;
	
	ReadProcessMemory(wesnotch_process, (void*) 0x017EED18, &gold_value, 4, &bytes_read);

	gold_value += 0xa90;

	ReadProcessMemory(wesnotch_process, (void*) gold_value, &gold_value, 4, &bytes_read);

	gold_value += 4;

	SIZE_T bytes_written = 0;
	DWORD new_gold_value = 500;
	
	WriteProcessMemory(wesnotch_process, (void*)gold_value, &(new_gold_value), 4, &bytes_written);

	return 0;
}