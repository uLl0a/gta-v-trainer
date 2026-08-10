#pragma once
#include <Windows.h>

namespace Config{
	//extern CSimpleIniA iniFile;
	//SI_Error ConfigInit();
	void ConfigRead();
	void ConfigSave();

	extern int OpenMenuKey;
};
