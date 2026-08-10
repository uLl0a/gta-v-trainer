#include "../scripts/Player.h"
#include "../Natives/Peds.h"
#include "../scripts/Weapon.h"
#include "../Natives/Vehicles.h"
#include "../scripts/Miscellaneous.h"
#include "../Natives/Weapons.h"
#include "../scripts/teleport.h"
#include "../Natives/enums.h"
#include "../scripts/Spawn.h"
#include "../scripts/Vehicle.h"
#include "../Routine/Routine.h"
#include "Menu.h"

using namespace Menu;

Hash $(std::string str)
{
	size_t len = str.size();
	unsigned int hash, i;
	for (hash = i = 0; i < len; ++i) {
		hash += tolower(str[i]);
		hash += (hash << 10);
		hash ^= (hash >> 6);
	}
	hash += (hash << 3);
	hash ^= (hash >> 11);
	hash += (hash << 15);
	return hash;
}

void Titles()
{
	switch (Menu::CurrentMenu)
	{
	case mainmenu:
	case PlayerSubMenu:
	case SelfOptionsSubMenu:
	case TeleportSubMenu:
	case tIpls:
	case SpawnSubMenu:
	case MiscellaneousSubMenu:
	case SettingSubMenu:
	case credits:
		Menu::Title("Lavian Trainer");
		DisableControls();
		break;
	case WeaponSubmenu:
	case GetWeaponsOptions:
	case GetMeleeOptionList:
	case GethandgunOptionList:
	case GetSmgOptionList:
	case GetShotgunOptionList:
	case GetAssaultOptionList:
	case GetMachineGunOptionList:
	case GetSniperOptionList:
	case GetHeavyGunOptionList:
	case GetThrowablesOptionList:
	case GetMiscellaneusOptionList:
		Sprite("shopui_title_gunclub", "shopui_title_gunclub", pos.x, pos.y + 0.0175f, 0.21f, 0.085f, 0, TitleRect.r, TitleRect.g, TitleRect.b, TitleRect.a);
		DisableControls();
		break;
	case VehicleSubMenu:
		Sprite("shopui_title_carmod", "shopui_title_carmod", pos.x, pos.y + 0.0175f, 0.21f, 0.085f, 0, TitleRect.r, TitleRect.g, TitleRect.b, TitleRect.a);
		DisableControls();
		break;
	case SpawnVehicleOptions:
		Sprite("shopui_title_carmod2", "shopui_title_carmod2", pos.x, pos.y + 0.0175f, 0.21f, 0.085f, 0, TitleRect.r, TitleRect.g, TitleRect.b, TitleRect.a);
		DisableControls();
		break;
	case CreatePedOptions:
	case SkinChangerOption:
		Sprite("shopui_title_tennis", "shopui_title_tennis", pos.x, pos.y + 0.0175f, 0.21f, 0.085f, 0, TitleRect.r, TitleRect.g, TitleRect.b, TitleRect.a);
		DisableControls();
		break;
	}
}
void Lavian::initializer()
{
		Titles();
		switch (Menu::CurrentMenu) {
		case mainmenu:
		{
			Menu::AddSubmenu("Player", PlayerSubMenu);
			Menu::AddSubmenu("Self Options", SelfOptionsSubMenu);
			Menu::AddSubmenu("Weapon", WeaponSubmenu);
			Menu::AddSubmenu("Vehicle", VehicleSubMenu);
			Menu::AddSubmenu("Spawn", SpawnSubMenu);
			Menu::AddSubmenu("Teleport", TeleportSubMenu);
			Menu::AddSubmenu("Miscellaneous", MiscellaneousSubMenu);
			Menu::AddSubmenu("Settings", SettingSubMenu);
			Menu::AddSubmenu("Credits", credits);
		}
		break;
#pragma region Player
		case PlayerSubMenu:
		{
			for (int i = 0; i < MAX_PLAYERS; i++) {
				if (NETWORK::NETWORK_IS_PLAYER_CONNECTED(i)) {
					if (Menu::Option(PLAYER::GET_PLAYER_NAME(i))) {
						Routine::selectedPlayer = i;
						Menu::LevelHandle::MoveMenu(SelectedPlayerOptions);
					}
				}
			}
		}
		break;
		case SelectedPlayerOptions:
		{
			Menu::Title(PLAYER::GET_PLAYER_NAME(Routine::selectedPlayer));
			if (Menu::Option("Steal Outfit")) { PlayerOptions::StealOutfit(); }
			if (Menu::Option("Teleport to player")) { PlayerOptions::teleport_to_player(); }
			Menu::AddSubmenu("Griefing", GriefingOptions);
		}
		break;
		case GriefingOptions:
		{
			Menu::Title(PLAYER::GET_PLAYER_NAME(Routine::selectedPlayer));
			if (Menu::Option("Cage player")) { PlayerOptions::Griefing::CagePlayer(); }
			if (Menu::Option("Airstrike player")) { PlayerOptions::Griefing::AirstrikePlayer(); }
			Menu::Toggle("Fire loop", Routine::fireloop);
			Menu::Toggle("Water loop", Routine::waterloop);
			if(Menu::Option("Attact to player")){ PlayerOptions::Griefing::attachtoplayer(); }
			if(Menu::Option("Detach from player")) { PlayerOptions::Griefing::attachtoplayer(); }
		}
		break;
#pragma endregion

#pragma region Self
		case SelfOptionsSubMenu:
		{
			Menu::AddSubmenu("Skin Changer", SkinChangerOption);
			if (Menu::Option("Clone ped")) { PlayerOptions::ClonePed();}
			if (Menu::Option("Clean ped")) { PlayerOptions::CleanPed(); }
			if (Menu::Option("Clear Wanted")) { PLAYER::CLEAR_PLAYER_WANTED_LEVEL(PLAYER::PLAYER_ID()); }
			Menu::Toggle("Never Wanted", Routine::neverwanted);
			Menu::Toggle("God mode", Routine::godmode);
			Menu::Toggle("Super Jump", Routine::superjump);
			Menu::Toggle("NoClip", Routine::noclip);
			Menu::Toggle("Fly mode", Routine::flymode);
			Menu::Toggle("Fast run", Routine::fastrun);
			Menu::Toggle("Fast swin", Routine::fastswim);
			Menu::Toggle("Ghost mode", Routine::ghostmode);
			Menu::Toggle("Dragon Breath", Routine::dragonbreath);
			//Menu::Toggle("Tiny Player", Routine::tinyPlayer);
			//Menu::Toggle("No Ragdoll", Routine::ragdoll);
			Menu::Toggle("Thermal vision", Routine::thermalvision);
			Menu::Toggle("Night vision", Routine::nightvision);
			Menu::Toggle("Unlimited Ability", Routine::ulimitedability);
		}
		break;
		case SkinChangerOption:
		{
			for (auto i = Peds.begin(); i != Peds.end(); ++i) {
				if (Menu::Option(i->first))
					PlayerOptions::ApplySkin(i->second);
			}
		}
		break;
#pragma endregion

#pragma region Weapon
		case WeaponSubmenu:
		{
			Menu::AddSubmenu("Get Weapon", GetWeaponsOptions);
			Menu::Toggle("No Reload", Routine::noreload);
			Menu::Toggle("Rapid fire", Routine::rapidfire);
			//Menu::Toggle("Money Gun 2K ~r~[RISKY]", Routine::moneygun);
			Menu::Toggle("Aimbot AI", Routine::aimbotAI);
			Menu::Toggle("Explosive ammo", Routine::explosiveammo);
			Menu::Toggle("Fire ammo", Routine::fireammo);
			Menu::Toggle("Explosive Mele", Routine::explosivemele);
			Menu::Toggle("Airstrike gun", Routine::airstrikegun);
			Menu::Toggle("Teleport weapon", Routine::tpweapon);
			Menu::Option("Infinite ammo");
			Menu::Option("Get Max ammo");
			Menu::Option("Get All Weapons");
			Menu::Option("Get All MK2 Weapons");
		}
		break;
		case GetWeaponsOptions:
		{
			Menu::AddSubmenu("Melee", GetMeleeOptionList);
			Menu::AddSubmenu("Handguns", GethandgunOptionList);
			Menu::AddSubmenu("smg", GetSmgOptionList);
			Menu::AddSubmenu("Shotguns", GetShotgunOptionList);
			Menu::AddSubmenu("Assault rifles", GetAssaultOptionList);
			Menu::AddSubmenu("Machine guns", GetMachineGunOptionList);
			Menu::AddSubmenu("Sniper rifles",GetSniperOptionList);
			Menu::AddSubmenu("Heavy weapons", GetHeavyGunOptionList);
			Menu::AddSubmenu("Throwables", GetThrowablesOptionList);
			Menu::AddSubmenu("Miscellaneous", GetMiscellaneusOptionList);
		}
		break;
		case GetMeleeOptionList:
		{
			for (auto i = melee.begin(); i != melee.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GethandgunOptionList:
		{
			for (auto i = handguns.begin(); i != handguns.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetSmgOptionList:
		{
			for (auto i = smg.begin(); i != smg.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetShotgunOptionList:
		{
			for (auto i = shotguns.begin(); i != shotguns.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}

		}
		break;
		case GetAssaultOptionList:
		{
			for (auto i = assault_rifles.begin(); i != assault_rifles.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetMachineGunOptionList:
		{
			for (auto i = machine_guns.begin(); i != machine_guns.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetSniperOptionList:
		{
			for (auto i = sniper_rifles.begin(); i != sniper_rifles.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}

		}
		break;
		case GetHeavyGunOptionList:
		{
			for (auto i = heavy_weapons.begin(); i != heavy_weapons.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetThrowablesOptionList:
		{
			for (auto i = throwables.begin(); i != throwables.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
		case GetMiscellaneusOptionList:
		{
			for (auto i = misc.begin(); i != misc.end(); ++i) {
				if (Menu::Option(i->first)) {
					WeaponOptions::GiveWeapon(i->second);
				}

			}
		}
		break;
#pragma endregion

#pragma region Vehicle
		case VehicleSubMenu:
		{
			if (Menu::Option("Fix vehicle")) { VehicleOptions::FixVehicle(); }
			Menu::Toggle("Invincible", Routine::VehInvincible);
			Menu::Toggle("Seat bealt", Routine::seatbelt);
			Menu::Toggle("Paint Random", Routine::paint_random);
			Menu::Toggle("Drift mode", Routine::driftmode);
		}
		break;
#pragma endregion

#pragma region Spawn
		case SpawnSubMenu:
		{
			Menu::AddSubmenu("Vehicles", SpawnVehicleOptions);
			Menu::AddSubmenu("Create ped", CreatePedOptions);
		}
		break;
		case SpawnVehicleOptions:
		{
			if (Menu::Option("Spawn vehicle by name")) {
				char* vehicle = Menu::CharInputs("FMMC_KEY_TIP8S", 20, "");
				SpawnOptions::SpawnVehicle($(vehicle));
			}
			for(auto i = vNames.begin(); i != vNames.end();++i){
				if (Menu::Option(i->first)) {
					SpawnOptions::SpawnVehicle(i->second);
				}
			}
		}
		break;
		case CreatePedOptions:
		{
			for (auto i = Peds.begin(); i != Peds.end(); ++i) {
				if (Menu::Option(i->first)) {
					SpawnOptions::CreatePed(i->second, ENTITY::GET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), 1), PED::GET_PED_TYPE(i->second), true);
				}
			}
		}
		break;
#pragma endregion

#pragma region Teleport
		case TeleportSubMenu:
		{
			if (Menu::Option("~p~Teleport to Waypoint")) {TeleportOptions::teleport_to_marker(eBlipSprite::BlipSpriteWaypoint); }
			if (Menu::Option("~c~Teleport foward")) { TeleportOptions::teleport_foward(); }
			if (Menu::Option("~y~Teleport to objetive")) { TeleportOptions::teleport_to_objetive(); }
			Menu::AddSubmenu("IPL Locations", tIpls);
		}
		break;
		case tIpls:
		{

		}
		break;
#pragma endregion

#pragma region Miscellaneous
		case MiscellaneousSubMenu:
		{
			if (Menu::Option("Skip cutscene")) { MiscellaneousOptions::SkipCutScenes(); }
		}
		break;
#pragma endregion

#pragma region Setting
		case SettingSubMenu:
		{

		}
		break;
#pragma endregion

#pragma region Credits
		case credits:
		{

		}
		break;
#pragma endregion

		}
		Menu::End();
}
