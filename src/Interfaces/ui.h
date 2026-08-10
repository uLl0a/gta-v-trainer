#pragma once
#include "../Natives/types.h"
#include "../Menu/Submenus.h"
#include <functional>
#include <iostream>

namespace Menu {
	extern int OptionCounter;
	extern int CurrentOption;
	extern SubMenus CurrentMenu;
	extern SubMenus MenusArray[1000];
	extern int OptionsArray[1000];
	extern int MenuLevel;
	extern bool SelectedPressed;
	extern bool LeftPressed;
	extern bool RightPressed;
	extern bool FirtsOpen;
	extern bool ControllerInputs;
	extern int maxVisOptions;

	extern Vector2 pos;

	// Colors
	extern RGBA Scroller;
	extern RGBA TitleRect;
	extern RGBA TitleText;
	extern RGBA OptionText;
	extern RGBA OptionRect;
	extern RGBA selectedTextClrs;

	void PlaySoundFrontend_default(char* sound);
	void DisableControls();
	void Draw_text(const char* text, float x, float y, float width, float height, int r, int g, int b, int a, int font, bool center);
	void Draw_rect(float x, float y, float width, float height, int r, int g, int b, int a);
	void Sprite(char* Streamedtexture, char* textureName, float x, float y, float width, float height, float rotation, int r, int g, int b, int a);
	bool Toggle(const char* option, bool& b00l);
	bool Int(const char* option,int & _int, int min, int max, int step);
	bool Float(const char* option, float& _float, float min, float max, float step);
	void Title(const char* title);
	bool Option(const char* option);
	bool AddSubmenu(const char* option, SubMenus newSub);
	char* CharInputs(char* WindowTitle, int buffer, char* text);
	void End();

	namespace LevelHandle {
		void MoveMenu(SubMenus menu);
		void BackMenu();
	};

	namespace Notification {
		void Feed(char* msg);
	};

	void Controls();
};

namespace KeyBind {
	extern DWORD OpenMenuKey;
	extern DWORD backKey;
	extern DWORD upKey;
	extern DWORD downKey;
	extern DWORD leftKey;
	extern DWORD rightKey;
	extern DWORD selectKey;
	extern unsigned int keyPressDelay;
	extern unsigned int keyPressPreviousTick;
	extern unsigned int keyPressDelay2;
	extern unsigned int keyPressPreviousTick2;
	extern unsigned int keyPressDelay3;
	extern unsigned int keyPressPreviousTick3;
};


