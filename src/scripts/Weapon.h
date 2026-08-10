#pragma once
#include "../Natives/types.h"
#include "../Natives/natives.h"

namespace WeaponOptions {
	void ExplosiveAmmo(Player player = PLAYER::PLAYER_ID());
	void FireAmmo(Player player = PLAYER::PLAYER_ID());
	void ExplosiveMele(Player player = PLAYER::PLAYER_ID());
	void NoReload(Player playerPed = PLAYER::PLAYER_PED_ID());
	void Rapidfire();
	void GiveWeapon(Hash weapon, Player playerPed = PLAYER::PLAYER_PED_ID());
	void AirstrikeGun();
	void TPweapon();
	void moneyGun(Ped playerPed = PLAYER::PLAYER_PED_ID());
};
