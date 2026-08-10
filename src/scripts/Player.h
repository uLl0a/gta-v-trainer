#pragma once
#include "../Natives/types.h"
#include "../Natives/natives.h"

#define MAX_PLAYERS 32

namespace PlayerOptions {
	void Godmode(bool toggle, Player ped = PLAYER::PLAYER_PED_ID(), Player player = PLAYER::PLAYER_ID());
	void CleanPed(Player ped = PLAYER::PLAYER_PED_ID());
	void GhostMode(bool toggle, Player ped = PLAYER::PLAYER_PED_ID());
	void SuperJump(Player player = PLAYER::PLAYER_ID());
	void FastRun(Player player = PLAYER::PLAYER_ID());
	void UnlimitedAbility(Player player = PLAYER::PLAYER_ID());
	void NeverWated(Player player = PLAYER::PLAYER_ID());
	void FastSwin(Player player = PLAYER::PLAYER_ID());
	void teleport_to_player();
	bool ApplySkin(Hash model);
	void NoRagdoll(bool toggle, Player Playerped = PLAYER::PLAYER_PED_ID());
	Ped ClonePed(Ped ped = PLAYER::PLAYER_PED_ID());
	void ClearAnimation(Player Playerped = PLAYER::PLAYER_PED_ID()); // Not implemented
	void DoAnimation(char *animName, char*animId,Player Playerped = PLAYER::PLAYER_PED_ID()); // Not implemented
	void ShotAtPed(Ped selected, Player Playerped = PLAYER::PLAYER_PED_ID());
	void AimbotAI();
	void AimbotPlayer(); // Not implemented
	void noClip();
	void FlyPlayer();
	void Nightvision(bool toggle);
	void thermalvision(bool toggle);
	void DragonBreath();
	void tinyPlayer(bool toggle);
	

	// Online
	void playerinfo();
	void StealOutfit();

	namespace Griefing {
		void fireloop();
		void waterloop();
		void CagePlayer();
		void AirstrikePlayer();
		void attachtoplayer();
		void detachfromplayer();
	};
}
