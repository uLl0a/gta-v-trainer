#include "Vehicle.h"
#include "../Interfaces/ui.h"

void VehicleOptions::PaintRandom(Player playerPed)
{
	if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, 0)) {
		Vehicle veh = PED::GET_VEHICLE_PED_IS_USING(playerPed);
		VEHICLE::SET_VEHICLE_CUSTOM_PRIMARY_COLOUR(veh, rand() % 255, rand() % 255, rand() % 255);
		if (VEHICLE::GET_IS_VEHICLE_PRIMARY_COLOUR_CUSTOM(veh))
			VEHICLE::SET_VEHICLE_CUSTOM_SECONDARY_COLOUR(veh, rand() % 255, rand() % 255, rand() % 255);
	}
	else
	{
		Menu::Notification::Feed("~r~Player Isn't In Vehicle");
	}
}

void VehicleOptions::FixVehicle(Player playerPed)
{
	if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, 0)) {
		VEHICLE::SET_VEHICLE_FIXED(PED::GET_VEHICLE_PED_IS_USING(playerPed));
		VEHICLE::SET_VEHICLE_DIRT_LEVEL(playerPed, 0);
	}
	else
		Menu::Notification::Feed("~r~Player Isn't In Vehicle");
}

void VehicleOptions::Invincible(bool toggle, Player playerPed)
{
	if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
		Vehicle veh = PED::GET_VEHICLE_PED_IS_USING(playerPed);
		ENTITY::SET_ENTITY_INVINCIBLE(veh, toggle);
		ENTITY::SET_ENTITY_PROOFS(veh, toggle, toggle, toggle, toggle, toggle, toggle, toggle, toggle);
		VEHICLE::SET_VEHICLE_TYRES_CAN_BURST(veh, !toggle);
		VEHICLE::SET_VEHICLE_WHEELS_CAN_BREAK(veh, !toggle);
		VEHICLE::SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(veh, !toggle);
	}
}

const int PED_FLAG_CAN_FLY_THRU_WINDSCREEN = 32;
void VehicleOptions::Seatbelt(bool toggle, Player playerPed)
{
	if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, 0))
		PED::GET_PED_CONFIG_FLAG(playerPed, PED_FLAG_CAN_FLY_THRU_WINDSCREEN, toggle);
}

void VehicleOptions::Driftmode() {
	static bool active;
	if (GetAsyncKeyState(VK_SHIFT)) {
		VEHICLE::SET_VEHICLE_REDUCE_GRIP(PED::GET_VEHICLE_PED_IS_IN(PLAYER::PLAYER_PED_ID(), 0), 1);
		active = true;
	}
	else if (active) {
		VEHICLE::SET_VEHICLE_REDUCE_GRIP(PED::GET_VEHICLE_PED_IS_IN(PLAYER::PLAYER_PED_ID(), 0), 0);
		active = false;
	}
}
