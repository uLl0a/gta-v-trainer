#pragma once
#include "../Natives/types.h"
#include "../Natives/natives.h"

namespace VehicleOptions {
	void PaintRandom(Player playerPed = PLAYER::PLAYER_PED_ID());
	void FixVehicle(Player playerPed = PLAYER::PLAYER_PED_ID());
	void Invincible(bool toggle,Player playerPed = PLAYER::PLAYER_PED_ID());
	void Seatbelt(bool toggle, Player playerPed = PLAYER::PLAYER_PED_ID());
	void Driftmode();
};
