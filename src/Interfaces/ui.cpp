#include "../Utils/keyboard.h"
#include "../Natives/natives.h"
#include "../Natives/enums.h"
#include "ui.h"
#include <string>

const int ChaletLondon = 0;
const int HouseScript = 1;
const int Monospace = 2;
const int CharletComprimeColonge = 4;
const int Pricedown = 7;

void Menu::Draw_rect(float x, float y, float width, float height, int r, int g, int b, int a)
{
	GRAPHICS::DRAW_RECT(x, y, width, height, r, g, b, a);
}

void Menu::Draw_text(const char* text, float x, float y, float width, float height,int r, int g, int b, int a, int font, bool center)
{
	UI::SET_TEXT_CENTRE(center);
	UI::SET_TEXT_COLOUR(r,g, b, a);
	UI::SET_TEXT_FONT(font);
	UI::SET_TEXT_SCALE(width, height);
	UI::SET_TEXT_DROPSHADOW(1, 0, 0, 0, 0);
	UI::SET_TEXT_EDGE(1, 0, 0, 0,0);
	UI::SET_TEXT_OUTLINE();
	UI::BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
	UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME((char*)text);
	UI::END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void Menu::Sprite(char* Streamedtexture, char* textureName, float x, float y, float width, float height, float rotation, int r, int g, int b, int a)
{
	if (!GRAPHICS::HAS_STREAMED_TEXTURE_DICT_LOADED(Streamedtexture))
	{
		GRAPHICS::REQUEST_STREAMED_TEXTURE_DICT(Streamedtexture, false);
	}
	else
	{
		GRAPHICS::DRAW_SPRITE(Streamedtexture,textureName, x, y,width, height, rotation,r, g, b, a);
	}
}

void Menu::PlaySoundFrontend_default(char* sound)
{
	AUDIO::PLAY_SOUND_FRONTEND(-1, sound, "HUD_FRONTEND_DEFAULT_SOUNDSET", 0);
}

int Menu::OptionCounter = 0;
int Menu::CurrentOption = 0;
int Menu::MenuLevel = 0;
Vector2 Menu::pos = {0.85f, 0.100f};
SubMenus Menu::CurrentMenu;
int Menu::maxVisOptions = 16;
bool Menu::FirtsOpen = false;
SubMenus Menu::MenusArray[1000];
int Menu::OptionsArray[1000];

bool Menu::SelectedPressed = false;
bool Menu::LeftPressed = false;
bool Menu::RightPressed = false;
bool Menu::ControllerInputs = true;

RGBA Menu::Scroller	    =			    { 255, 255, 255, 200 };
RGBA Menu::TitleRect    =				{ 255, 255, 255, 255 };
RGBA Menu::TitleText    =               { 30, 135, 175,  255 };
RGBA Menu::OptionText   =				{ 255, 255, 255, 255 };
RGBA Menu::OptionRect   =				{ 0  ,   0,   0, 200 };
RGBA Menu::selectedTextClrs =           { 0,     0,   0, 255 };

void Menu::Title(const char* title)
{
	Draw_text(title, pos.x, pos.y, 0.85f, 0.85f, TitleText.r, TitleText.g, TitleText.b, TitleText.a,Pricedown, true);
	Sprite("shopui_title_gr_gunmod", "shopui_title_gr_gunmod", pos.x, pos.y + 0.0175f, 0.21f, 0.085f, 0, TitleRect.r, TitleRect.g, TitleRect.b, TitleRect.a);
}

void Menu::DisableControls() 
{
	UI::HIDE_HELP_TEXT_THIS_FRAME();
	CAM::SET_CINEMATIC_BUTTON_ACTIVE(0);
	UI::HIDE_HUD_COMPONENT_THIS_FRAME(10);
	UI::HIDE_HUD_COMPONENT_THIS_FRAME(6);
	UI::HIDE_HUD_COMPONENT_THIS_FRAME(7);
	UI::HIDE_HUD_COMPONENT_THIS_FRAME(9);
	UI::HIDE_HUD_COMPONENT_THIS_FRAME(8);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlNextCamera, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlCharacterWheel, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlMeleeAttackLight, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlMeleeAttackHeavy, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlMultiplayerInfo, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlPhone, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlMeleeAttackAlternate, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlVehicleCinCam, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlMapPointOfInterest, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlVehicleRadioWheel, true);
	CONTROLS::DISABLE_CONTROL_ACTION(2, eControl::ControlVehicleHeadlight, true);
	
}

bool Menu::Option(const char* option)
{
	OptionCounter++;
	bool onThis = CurrentOption == OptionCounter ? true : false;

	if (CurrentOption <= maxVisOptions && OptionCounter <= maxVisOptions) {
		Draw_text(option, pos.x - 0.100f, OptionCounter * 0.035f + 0.125f, 0.45f, 0.45f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, false);
		Draw_rect(pos.x, OptionCounter * 0.035f + 0.140f, 0.21f, 0.035f, OptionRect.r, OptionRect.g, OptionRect.b, OptionRect.a);
		onThis ? Draw_rect(pos.x, OptionCounter * 0.035f + 0.140f, 0.21f, 0.035f, Scroller.r, Scroller.g, Scroller.b, Scroller.a) : NULL;
	}
	else if (Menu::OptionCounter > (Menu::CurrentOption - Menu::maxVisOptions) && Menu::OptionCounter <= Menu::CurrentOption) {
		Draw_text(option, pos.x - 0.100f, (OptionCounter - (CurrentOption - maxVisOptions)) * 0.035f + 0.125f, 0.45f, 0.45f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, false);
		Draw_rect(pos.x, (OptionCounter - (CurrentOption - 16)) * 0.035f + 0.140f, 0.21f, 0.035f, OptionRect.r, OptionRect.g, OptionRect.b, OptionRect.a);
		onThis ? Draw_rect(pos.x, (OptionCounter - (CurrentOption - 16)) * 0.035f + 0.140f, 0.21f, 0.035f, Scroller.r, Scroller.g, Scroller.b, Scroller.a) : NULL;
	}

	if (CurrentOption == OptionCounter) {
		if (SelectedPressed)
			return true;
	}

	return false;
}

bool Menu::AddSubmenu(const char* option, SubMenus newSub)
{
	Option(option);

	if (CurrentOption <= maxVisOptions && OptionCounter <= maxVisOptions)
		Draw_text("~c~>~b~>", pos.x + 0.100f, OptionCounter * 0.035f + 0.125f, 0.35f, 0.35f, OptionText.r, OptionText.g, OptionText.b, OptionText.a,CharletComprimeColonge, true);
	else if (OptionCounter > CurrentOption - maxVisOptions && OptionCounter <= CurrentOption)
		Draw_text("~c~>~b~>", pos.x + 0.092f, (OptionCounter -(CurrentOption - maxVisOptions)* 0.035f + 0.12f), 0.35f, 0.35f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);

	if (OptionCounter == CurrentOption && SelectedPressed) {
		LevelHandle::MoveMenu(newSub);
		return true;
	}
	return false;
}

bool Menu::Toggle(const char* option, bool& b00l)
{
	Option(option);
	if (b00l)
	{
		if (CurrentOption <= maxVisOptions && OptionCounter <= maxVisOptions)
			Sprite("shared", b00l ? "medaldot_32" : "emptydot_32", (pos.x + 0.078f), (OptionCounter * 0.035f + pos.y + 0.042f), 0.015f, 0.027f, 255, b00l ? 0 : 210, b00l ? 255 : 0, b00l ? 30 : 0, 250);
		else if (OptionCounter > CurrentOption - maxVisOptions && OptionCounter <= CurrentOption)
			Sprite("shared", b00l ? "medaldot_32" : "emptydot_32", (pos.x + 0.078f), ((OptionCounter - (CurrentOption - maxVisOptions)) * 0.035f + pos.y + 0.042f), 0.015f, 0.027f, 255, b00l ? 0 : 210, b00l ? 255 : 0, b00l ? 30 : 0, 255);
	}
	if (OptionCounter == CurrentOption && SelectedPressed) {
		b00l ^= 1;
		return true;
	}
	return false;
}

bool Menu::Int(const char* option,int & _int, int min, int max, int step)
{
	Option(option);
	bool onThis = CurrentOption == OptionCounter ? true : false;
	if(onThis){
		if(LeftPressed)
			_int < max ? _int += step : _int = min;
		else if(RightPressed)
			_int >= min ? _int -= step : _int = max;

		_int < min ? _int = max : _int > max ? _int = min : NULL;
	}

	std::string str = ("<" + std::to_string(_int) + "/" + std::to_string(max) + ">");
	const char* text = str.c_str();

	if (CurrentOption <= maxVisOptions && OptionCounter <= maxVisOptions)
		onThis ? Draw_text(text, pos.x + 0.077f, OptionCounter * 0.035f + pos.y + 0.030f, 0.32f, 0.32f, selectedTextClrs.r, selectedTextClrs.g, selectedTextClrs.b, selectedTextClrs.a, CharletComprimeColonge, true) : Draw_text(text, pos.x + 0.077f, OptionCounter * 0.035f + pos.y + 0.030f, 0.32f, 0.32f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);
	else if(OptionCounter > CurrentOption - maxVisOptions && OptionCounter <= CurrentOption)
		onThis ? Draw_text(text, pos.x + 0.077f, (OptionCounter - (CurrentOption - maxVisOptions) * 0.035f + pos.y + 0.030f), 0.32f, 0.32f, selectedTextClrs.r, selectedTextClrs.g, selectedTextClrs.b, selectedTextClrs.a, CharletComprimeColonge, true) : Draw_text(text, pos.x + 0.077f, (OptionCounter - (CurrentOption - maxVisOptions) * 0.035f + pos.y + 0.030f), 0.32f, 0.32f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);

	if (OptionCounter == CurrentOption && SelectedPressed) return true;
	else if (OptionCounter == CurrentOption && RightPressed) return true;
	else if (OptionCounter == CurrentOption && LeftPressed) return true;
	else
		return false;
}

bool Menu::Float(const char* option, float & _float, float min, float max, float step)
{
	Option(option);
	bool onThis = CurrentOption == OptionCounter ? true : false;
	if (onThis) {
		if (LeftPressed)
			_float < max ? _float += step : _float = min;
		else if (RightPressed)
			_float >= min ? _float -= step : _float = max;

		_float < min ? _float = max : _float > max ? _float = min : NULL;
	}

	std::string n = std::to_string(_float);
	std::string str = ("<" + n.substr(0,(n.length() - 4)) + "/" + std::to_string(max) + ">");
	const char* text = str.c_str();

	if (CurrentOption <= maxVisOptions && OptionCounter <= maxVisOptions)
		onThis ? Draw_text(text, pos.x + 0.077f, OptionCounter * 0.035f + pos.y + 0.030f, 0.32f, 0.32f, selectedTextClrs.r, selectedTextClrs.g, selectedTextClrs.b, selectedTextClrs.a, CharletComprimeColonge, true) : Draw_text(text, pos.x + 0.077f, OptionCounter * 0.035f + pos.y + 0.030f, 0.32f, 0.32f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);
	else if (OptionCounter > CurrentOption - maxVisOptions && OptionCounter <= CurrentOption)
		onThis ? Draw_text(text, pos.x + 0.077f, (OptionCounter - (CurrentOption - maxVisOptions) * 0.035f + pos.y + 0.030f), 0.32f, 0.32f, selectedTextClrs.r, selectedTextClrs.g, selectedTextClrs.b, selectedTextClrs.a, CharletComprimeColonge, true) : Draw_text(text, pos.x + 0.077f, (OptionCounter - (CurrentOption - maxVisOptions) * 0.035f + pos.y + 0.030f), 0.32f, 0.32f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);

	if (OptionCounter == CurrentOption && SelectedPressed) return true;
	else if (OptionCounter == CurrentOption && RightPressed) return true;
	else if (OptionCounter == CurrentOption && LeftPressed) return true;
	else
		return false;
}

void Menu::End()
{
	std::string str = (std::to_string(CurrentOption) + " / " + std::to_string(OptionCounter));
	const char* text = str.c_str();

	if (OptionCounter >= 16) {
		Draw_text(text, pos.x + 0.078f, 0.72f, 0.35f, 0.35f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);
		Draw_rect(pos.x, 0.7365f, 0.21f, 0.035f, OptionRect.r, OptionRect.g, OptionRect.b, OptionRect.a);
	}
	else if (OptionCounter > 0) {
		Draw_text(text, pos.x + 0.078f, (OptionCounter + 1) * 0.035f + 0.125f, 0.35f, 0.35f, OptionText.r, OptionText.g, OptionText.b, OptionText.a, CharletComprimeColonge, true);
		Draw_rect(pos.x, (OptionCounter + 1) * 0.035f + 0.1415f, 0.21f, 0.035f, OptionRect.r, OptionRect.g, OptionRect.b, OptionRect.a);
	}
}

char* Menu::CharInputs(char* WindowTitle, int buffer, char* text)
{
	GAMEPLAY::DISPLAY_ONSCREEN_KEYBOARD(0, WindowTitle, "", text, "","", "", buffer);
	while (GAMEPLAY::UPDATE_ONSCREEN_KEYBOARD() == 0) WAIT(0);
	if (!GAMEPLAY::GET_ONSCREEN_KEYBOARD_RESULT()) return "";
	return GAMEPLAY::GET_ONSCREEN_KEYBOARD_RESULT();
}

unsigned int KeyBind::keyPressDelay = 200;
unsigned int KeyBind::keyPressPreviousTick = GetTickCount();
unsigned int KeyBind::keyPressDelay2 = 100;
unsigned int KeyBind::keyPressPreviousTick2 = GetTickCount();
unsigned int KeyBind::keyPressDelay3 = 140;
unsigned int KeyBind::keyPressPreviousTick3 = GetTickCount();
DWORD KeyBind::OpenMenuKey = VK_MULTIPLY;
DWORD KeyBind::backKey = VK_NUMPAD0;
DWORD KeyBind::upKey = VK_NUMPAD8;
DWORD KeyBind::downKey = VK_NUMPAD2;
DWORD KeyBind::leftKey = VK_NUMPAD4;
DWORD KeyBind::rightKey = VK_NUMPAD6;
DWORD KeyBind::selectKey = VK_NUMPAD5;

void Menu::LevelHandle::MoveMenu(SubMenus menu)
{
	MenusArray[MenuLevel] = CurrentMenu;
    OptionsArray[MenuLevel] = CurrentOption;
    MenuLevel++;
	CurrentMenu = menu;
	CurrentOption = 1;
}

void Menu::LevelHandle::BackMenu()
{
	MenuLevel--;
	CurrentMenu = MenusArray[MenuLevel];
	CurrentOption = OptionsArray[MenuLevel];
}

void Menu::Controls()
{
	SelectedPressed = false;
	RightPressed = false;
	LeftPressed = false;
	if (GetTickCount() - KeyBind::keyPressPreviousTick > KeyBind::keyPressDelay) {
		if (GetTickCount() - KeyBind::keyPressPreviousTick2 > KeyBind::keyPressDelay2) {
			if (GetTickCount() - KeyBind::keyPressPreviousTick3 > KeyBind::keyPressDelay3) {
				if (IsKeyPressed(KeyBind::OpenMenuKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlScriptRB) && CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlPhoneRight) && Menu::ControllerInputs) {
					Menu::MenuLevel == 0 ? Menu::LevelHandle::MoveMenu(SubMenus::mainmenu) : Menu::MenuLevel == 1 ? Menu::LevelHandle::BackMenu() : NULL;
					KeyBind::keyPressPreviousTick = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::backKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlFrontendCancel) && Menu::ControllerInputs) {
					Menu::MenuLevel > 0 ? Menu::LevelHandle::BackMenu() : NULL;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("BACK");
					KeyBind::keyPressPreviousTick = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::upKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlFrontendUp) && Menu::ControllerInputs) {
					Menu::CurrentOption > 1 ? Menu::CurrentOption-- : Menu::CurrentOption = Menu::OptionCounter;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("NAV_UP_DOWN");
					KeyBind::keyPressPreviousTick2 = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::downKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlFrontendDown) && Menu::ControllerInputs) {
					Menu::CurrentOption < Menu::OptionCounter ? Menu::CurrentOption++ : Menu::CurrentOption = 1;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("NAV_UP_DOWN");
					KeyBind::keyPressPreviousTick2 = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::leftKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlPhoneLeft) && Menu::ControllerInputs) {
					Menu::LeftPressed = true;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("NAV_UP_DOWN");
					KeyBind::keyPressPreviousTick3 = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::rightKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlPhoneRight) && Menu::ControllerInputs) {
					Menu::RightPressed = true;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("NAV_UP_DOWN");
					KeyBind::keyPressPreviousTick3 = GetTickCount();
				}
				else if (IsKeyPressed(KeyBind::selectKey) || CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, eControl::ControlFrontendAccept) && Menu::ControllerInputs) {
					Menu::SelectedPressed = true;
					if (Menu::MenuLevel > 0)
						Menu::PlaySoundFrontend_default("SELECT");
					KeyBind::keyPressPreviousTick = GetTickCount();
				}
			}
		}
	}
	Menu::OptionCounter = 0;
}

void Menu::Notification::Feed(char* msg)
{
	UI::SET_TEXT_OUTLINE();
	UI::BEGIN_TEXT_COMMAND_THEFEED_POST("STRING");
	UI::ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(msg);
	UI::END_TEXT_COMMAND_THEFEED_POST_TICKER(false, false);
}
