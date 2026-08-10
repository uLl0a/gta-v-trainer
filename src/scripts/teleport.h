#pragma once
#include "../Natives/types.h"

namespace TeleportOptions {
	bool ground_found(Ped ped, Vector3 coords);
	Vector3 get_coords_infront_of_player(Player ped = PLAYER::PLAYER_PED_ID(),int distance = 10);
	void teleport_to_coords(Vector3 coords, Entity ped = PLAYER::PLAYER_PED_ID());
	void teleport_to_marker(Blip blip);
	void teleport_foward(Entity ped = PLAYER::PLAYER_PED_ID(), int distance = 10);
	void teleport_to_objetive();
};

