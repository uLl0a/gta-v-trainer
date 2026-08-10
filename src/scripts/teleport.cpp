#include "../Natives/natives.h"
#include "../Natives/enums.h"
#include "../Natives/Weapons.h"
#include "../Utils/GTAmath.h"
#include "../Interfaces/ui.h"
#include "teleport.h"
#include <Windows.h>

bool TeleportOptions::ground_found(Ped ped, Vector3 coords)
{
	static float groundCheckHeight[] =
	{ 100.0, 150.0, 50.0, 0.0, 200.0, 250.0, 300.0, 350.0, 400.0, 450.0, 500.0, 550.0, 600.0, 650.0, 700.0, 750.0, 800.0 };
	for (int i = 0; i < sizeof(groundCheckHeight) / sizeof(float); i++) {
		ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped, coords.x, coords.y, groundCheckHeight[i], 0, 0, 1);
		WAIT(100);
		if (GAMEPLAY::GET_GROUND_Z_FOR_3D_COORD(coords.x, coords.y, groundCheckHeight[i], &coords.z, 0)) {
			return true;
		}
	}
	return false;
}

Vector3 TeleportOptions::get_coords_infront_of_player(Player ped,int distance)
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(ped, false);
	float heading = ENTITY::GET_ENTITY_HEADING(ped);
	coords.x += (float)distance * (float)sin(GTAmath::DegreeToradian(heading)) * -1;
	coords.y += (float)distance * (float)cos(GTAmath::DegreeToradian(heading));
	return coords;
}

void TeleportOptions::teleport_to_coords(Vector3 coords , Entity ped)
{
	if (PED::IS_PED_IN_ANY_VEHICLE(ped, 0))
		ped = PED::GET_VEHICLE_PED_IS_IN(PLAYER::PLAYER_PED_ID(), 0);

	ENTITY::SET_ENTITY_COORDS(ped, coords.x, coords.y, coords.z, 0, 0, 0, 1);
	WAIT(0);
}

void TeleportOptions::teleport_to_marker(Blip blip)
{
	if (UI::DOES_BLIP_EXIST)
	{
		Blip WaypointHandle = UI::GET_FIRST_BLIP_INFO_ID(blip);
		Vector3 coords = UI::GET_BLIP_COORDS(WaypointHandle);
		Entity ped = PLAYER::PLAYER_PED_ID();

		if (PED::IS_PED_IN_ANY_VEHICLE(ped, 0))
			ped = PED::GET_VEHICLE_PED_IS_IN(PLAYER::PLAYER_PED_ID(), 0);
	
		if (!ground_found(ped, coords)){
			coords.z += 1000;
			WEAPON::GIVE_DELAYED_WEAPON_TO_PED(PLAYER::PLAYER_PED_ID(), 0xFBAB5776, 1, 0);
		}

		ENTITY::SET_ENTITY_COORDS(ped, coords.x, coords.y, coords.z + 3.0, 0, 0, 0, 1);
		WAIT(0);
	}

}

void TeleportOptions::teleport_foward(Entity player, int distance)
{
	Vector3 coords = get_coords_infront_of_player();
	teleport_to_coords(coords);
}

void TeleportOptions::teleport_to_objetive()
{
	bool BlipFound = false;
	Vector3 coords = { 0,0,0 };
	Player player = PLAYER::PLAYER_PED_ID();
	if (PED::IS_PED_IN_ANY_VEHICLE(player, 0))
		player = PED::GET_VEHICLE_PED_IS_IN(player, 0);

	for (int i = 0; i <= 1000; i++) {
		Blip BlipIterator = UI::IS_WAYPOINT_ACTIVE() ? UI::_GET_BLIP_INFO_ID_ITERATOR() : eBlipSprite::BlipSpriteStandard;
		for (Blip x = UI::GET_FIRST_BLIP_INFO_ID(BlipIterator); UI::DOES_BLIP_EXIST(x) != 0; x = UI::GET_NEXT_BLIP_INFO_ID(BlipIterator)) {
			if (UI::GET_BLIP_INFO_ID_TYPE(x) == eBlipColor::ColorPlayer && UI::GET_BLIP_COLOUR(x) == eBlipColor::ColorYellowMission != eBlipColor::ColorBlue && UI::IS_BLIP_ON_MINIMAP(x) == true) {
				coords = UI::GET_BLIP_INFO_ID_COORD(x);
				BlipFound = true;
				ENTITY::SET_ENTITY_COORDS(player, coords.x, coords.y, coords.z + 3.0, 0, 0, 0, 1);
				WAIT(0);
			}
		}
	}

	if (!BlipFound) {
		Blip x = UI::GET_FIRST_BLIP_INFO_ID(eBlipSprite::BlipSpriteRaceFinish);
		if (UI::DOES_BLIP_EXIST(x) != 0) {
			coords = UI::GET_BLIP_INFO_ID_COORD(x);
			BlipFound = true;
			WAIT(0);
		}
	}
	BlipFound ? ENTITY::SET_ENTITY_COORDS(player, coords.x, coords.y, coords.z + 3.0, 0, 0, 0, 1) : Menu::Notification::Feed("~o~Objective not found");
}
