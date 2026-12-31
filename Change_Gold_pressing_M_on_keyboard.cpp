#include <Windows.h>

void injected_thread() { 
	while (true) {

		if (GetAsyncKeyState('M')) {
			DWORD* player_base = (DWORD*)0x017EED18;
			DWORD* game_base = (DWORD*)(*player_base + 0xA90);
			DWORD* gold = (DWORD*)(*game_base + 4);
			*gold = 999;
		}

		Sleep(1);
	}
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvRserved) {
	
	
	if (fdwReason == DLL_PROCESS_ATTACH) {
		/* Execute the DLL only when it is loaded into the process*/
		CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)injected_thread, NULL, 0, NULL);
		/* We create a thread to avoid a deadlock of the program. Dll_main used 
		a block of global sync called Loader Lock */
	}

	return true;
}