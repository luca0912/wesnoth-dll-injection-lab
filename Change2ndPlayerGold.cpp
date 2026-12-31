#include <Windows.h>
#include <stdio.h>

char current_iteration = 0;

__declspec(naked) void codecave() {

	__asm {
		pushad
		inc byte ptr [current_iteration]
		cmp byte ptr [current_iteration], 19
		jne no_change

		mov byte ptr [current_iteration], 1

	no_change:
		cmp byte ptr [current_iteration], 2
		jne no_instruction
		popad
	}
	
	static DWORD print_function = 0x5E9630;
	static DWORD ret_address = 0x5ED12E;
	static char gold_byte_array[4] = { 0 };
	DWORD* player_base;
	DWORD* game_base;
	DWORD* gold;
	

	__asm {
		pushad
	}

	player_base = (DWORD*) 0x017EED18;
	game_base = (DWORD*)(*player_base + 0xA90);
	gold = (DWORD*)(*game_base + 0x274);
	sprintf_s(gold_byte_array, 4, "%d", *gold);

	__asm {
		popad /*restore registers*/
		pushad /*resave registers*/
		mov eax, DWORD ptr ds:[edx]
		mov bl, gold_byte_array[0]
		mov byte ptr ds:[eax], bl
		mov bl, gold_byte_array[1]
		mov byte ptr ds:[eax+1], bl
		mov bl, gold_byte_array[2]
		mov byte ptr ds:[eax+2], bl
		pushad
	}
		
	__asm {
	no_instruction:
		popad
		call print_function
		jmp ret_address
	}
}



BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {

	DWORD old_protect;
	unsigned char* hook_location = (unsigned char*)0x5ED129;

	switch (fdwReason) {
	case DLL_PROCESS_ATTACH: 
		VirtualProtect((void*)hook_location, 5, PAGE_EXECUTE_READWRITE, &old_protect);
		*hook_location = 0xE9;
		*(DWORD*)(hook_location + 1) = (DWORD)&codecave - ((DWORD)hook_location + 5);
	}

	return true;
}