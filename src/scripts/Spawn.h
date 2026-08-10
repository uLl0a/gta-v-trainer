#pragma once
#include "../Natives/types.h"
#include <map>
#include <iostream>
#include "../Natives/natives.h"

namespace SpawnOptions {
	void SpawnVehicle(Hash model, Player ped = PLAYER::PLAYER_PED_ID());
	Ped CreatePed(Hash ped, Vector3 coords, int ped_type, bool network_handle);
};