#include "Weapon.h"
#include "teleport.h"
#include "../Natives/natives.h"
#include "../Natives/enums.h"
#include "../Utils/GTAmath.h"

void WeaponOptions::ExplosiveAmmo(Player player)
{
	GAMEPLAY::SET_EXPLOSIVE_AMMO_THIS_FRAME(player);
}

void WeaponOptions::FireAmmo(Player player)
{
	GAMEPLAY::SET_FIRE_AMMO_THIS_FRAME(player);
}

void WeaponOptions::ExplosiveMele(Player player)
{
	GAMEPLAY::SET_EXPLOSIVE_MELEE_THIS_FRAME(player);
}

void WeaponOptions::GiveWeapon(Hash weapon, Player playerPed)
{
	WEAPON::GIVE_DELAYED_WEAPON_TO_PED(playerPed, weapon, 8000, 0);
	WAIT(0);
}

void WeaponOptions::NoReload(Player playerPed)
{
	Hash CurrentWeapon;

	if (WEAPON::GET_CURRENT_PED_WEAPON(playerPed, &CurrentWeapon, 1)) {
		if (WEAPON::IS_WEAPON_VALID(CurrentWeapon)) {
			int MaxAmmo;
			if (WEAPON::GET_MAX_AMMO(playerPed, CurrentWeapon, &MaxAmmo)) {
				WEAPON::SET_PED_AMMO(playerPed, CurrentWeapon, MaxAmmo);
				MaxAmmo = WEAPON::GET_MAX_AMMO_IN_CLIP(playerPed, CurrentWeapon, 1);
				if (MaxAmmo > 0)
					WEAPON::SET_AMMO_IN_CLIP(playerPed, CurrentWeapon, MaxAmmo);
			}
		}
	}
}
// FIX HERE
void WeaponOptions::Rapidfire()
{
	Player playerPed = PLAYER::PLAYER_PED_ID();
	if (!PED::IS_PED_IN_ANY_VEHICLE(playerPed, 0)) {
		PLAYER::DISABLE_PLAYER_FIRING(playerPed, true);
		Vector3 gameplayCam = CAM::GET_GAMEPLAY_CAM_COORD();
		Vector3 gameplayCamRot = CAM::GET_GAMEPLAY_CAM_ROT(0);
		Vector3 gameplayCamDirection = GTAmath::RotateToDirection(gameplayCamRot);
		Vector3 startCoords = GTAmath::Addvector(gameplayCam, (GTAmath::Multiplyvector(gameplayCamDirection, 1.0f)));
		Vector3 endCoords = GTAmath::Addvector(startCoords, (GTAmath::Multiplyvector(gameplayCamDirection, 500.0f)));
		Hash weapon;
		WEAPON::GET_CURRENT_PED_WEAPON(playerPed, &weapon, true);
		if (CONTROLS::IS_CONTROL_PRESSED(2, 208) || (GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
			PED::SET_PED_SHOOTS_AT_COORD(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(PLAYER::GET_PLAYER_INDEX()), endCoords.x, endCoords.y, endCoords.z, true);
			GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(startCoords.x, startCoords.y, startCoords.z, endCoords.x, endCoords.y, endCoords.z, 50, true, weapon, playerPed, true, true, 0xbf800000);
		}
	}
}

void WeaponOptions::AirstrikeGun()
{
	Vector3 coords;
	if (WEAPON::GET_PED_LAST_WEAPON_IMPACT_COORD(PLAYER::PLAYER_PED_ID(), &coords)) {
		Hash airStrike = GAMEPLAY::GET_HASH_KEY("WEAPON_AIRSTRIKE_ROCKET");
		WEAPON::REQUEST_WEAPON_ASSET(airStrike, 31, false);
		while (!WEAPON::HAS_WEAPON_ASSET_LOADED(airStrike)) WAIT(0);

		GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(coords.x, coords.y, coords.z + 30.f, coords.x, coords.y, coords.z, 250, true, airStrike, PLAYER::PLAYER_PED_ID(), true, false, 0xbf800000);
	}
}

void WeaponOptions::TPweapon()
{
	Vector3 coords;
	if (WEAPON::GET_PED_LAST_WEAPON_IMPACT_COORD(PLAYER::PLAYER_PED_ID(), &coords)) {
		TeleportOptions::teleport_to_coords(coords);
	}
}

// Detectable
void WeaponOptions::moneyGun(Ped playerPed)
{
	Vector3 coords;
	if (WEAPON::GET_PED_LAST_WEAPON_IMPACT_COORD(PLAYER::PLAYER_PED_ID(), &coords)) {
		WEAPON::REQUEST_WEAPON_ASSET(ePickupHash::PICKUP_MONEY_PAPER_BAG, 31, false);
		while (!WEAPON::HAS_WEAPON_ASSET_LOADED(ePickupHash::PICKUP_MONEY_PAPER_BAG)) WAIT(0);
		OBJECT::CREATE_AMBIENT_PICKUP(ePickupType::PickupTypeMoneyPaperBag, coords.x, coords.y, coords.z, 0, 2500, ePickupHash::PICKUP_MONEY_PAPER_BAG, false, true);
	}
}
