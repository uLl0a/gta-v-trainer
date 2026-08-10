#include "Utils/keyboard.h"
#include "Natives/natives.h"
#include "Logs/logs.h"
#include "Menu/Menu.h"
#include "Interfaces/ui.h"
#include "Routine/Routine.h"
#include <Windows.h>

void main()
{
    while(true){
		Menu::Controls();
		Routine::UpdateLoop();
		Lavian::initializer();
        WAIT(0);
    }
}

void ScriptMain()
{
    srand(GetTickCount());
    main();
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved)
{
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		scriptRegister(hInstance, ScriptMain);
		keyboardHandlerRegister(OnKeyboardMessage);
		break;
	case DLL_PROCESS_DETACH:
		scriptUnregister(hInstance);
		keyboardHandlerUnregister(OnKeyboardMessage);
		break;
	}
	return TRUE;
}
