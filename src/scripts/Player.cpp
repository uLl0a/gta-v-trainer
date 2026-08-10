#include "Player.h"
#include "../Natives/natives.h"
#include "../Utils/GTAmath.h"
#include "../Routine/Routine.h"
#include "../Natives/types.h"
#include "../Natives/enums.h"
#include "../Menu/Menu.h"

void PlayerOptions::teleport_to_player()
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), true);
	if (PED::IS_PED_SITTING_IN_ANY_VEHICLE(PLAYER::PLAYER_PED_ID()))
		ENTITY::SET_ENTITY_COORDS(PED::GET_VEHICLE_PED_IS_USING(PLAYER::PLAYER_PED_ID()), coords.x, coords.y, coords.z, 1, 0, 0, 1);
	else
		ENTITY::SET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), coords.x, coords.y, coords.z, 1, 0, 0, 1);
}

bool PlayerOptions::ApplySkin(Hash model)
{
	if (!STREAMING::IS_MODEL_IN_CDIMAGE(model) || !STREAMING::IS_MODEL_VALID(model))
		return false;

	STREAMING::REQUEST_MODEL(model);

	while (!STREAMING::HAS_MODEL_LOADED(model)) { WAIT(0); }

	Vehicle veh = NULL;
	Player playerPed = PLAYER::PLAYER_PED_ID();
	Player player = PLAYER::PLAYER_ID();

	if (PED::IS_PED_IN_ANY_VEHICLE(playerPed, 0))
		veh = PED::GET_VEHICLE_PED_IS_USING(playerPed);

	PLAYER::SET_PLAYER_MODEL(player, model);
	PED::SET_PED_DEFAULT_COMPONENT_VARIATION(playerPed);
	WAIT(0);

	if (veh != NULL)
		PED::SET_PED_INTO_VEHICLE(playerPed, veh, -1);

	WAIT(100);
	STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);

	return true;
}

void PlayerOptions::NoRagdoll(bool toggle, Player Playerped)
{
	PED::SET_PED_RAGDOLL_ON_COLLISION(Playerped, !toggle);
	PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(Playerped, !toggle);
	PED::SET_PED_CAN_RAGDOLL(Playerped, !toggle);
}

Ped PlayerOptions::ClonePed(Ped ped)
{
	if (ENTITY::DOES_ENTITY_EXIST(ped) && !ENTITY::IS_ENTITY_DEAD(ped))
		return PED::CLONE_PED(ped, ENTITY::GET_ENTITY_HEADING(ped), 1, 1);
	return -1;
}

void PlayerOptions::ClearAnimation(Player Playerped)
{

}

void PlayerOptions::DoAnimation(char* animName, char* animId, Player Playerped)
{
}

void PlayerOptions::ShotAtPed(Ped selected, Player Playerped)
{
	Vector3 Mouth = PED::GET_PED_BONE_COORDS(selected, eBone::SKEL_Head, 0.1f, 0.0f, 0.0f);
	Vector3 gameplayCam = CAM::GET_GAMEPLAY_CAM_COORD();
	Vector3 gameplayCamRot = CAM::GET_GAMEPLAY_CAM_ROT(0);
	Vector3 gameplayCamDirection = GTAmath::RotateToDirection(gameplayCamRot);
	Vector3 startCoords = GTAmath::Addvector(gameplayCam, (GTAmath::Multiplyvector(gameplayCamDirection, 1.0f)));
	Vector3 endCoords = Mouth;
	Hash weapon;
	WEAPON::GET_CURRENT_PED_WEAPON(Playerped, &weapon, true);
	GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(startCoords.x, startCoords.y, startCoords.z, endCoords.x, endCoords.y, endCoords.z, 50, true, weapon, Playerped, true, true, 0xbf800000);
}

// FIX HERE
void PlayerOptions::AimbotAI()
{
	if (PED::IS_PED_SHOOTING(NULL)) {
		const int ElementAmout = 1;
		const int ArrSize = ElementAmout * 2 + 2;
		Ped* peds = new Ped[ArrSize];
		peds[0] = ElementAmout;
		Ped pedfound = PED::GET_PED_NEARBY_PEDS(PLAYER::PLAYER_PED_ID(), peds, -1);
		for (int i = 0; i < pedfound; i++) {
			int OffsetID = i * 2 + 2;
			if (ENTITY::DOES_ENTITY_EXIST(peds[OffsetID]) && PLAYER::PLAYER_PED_ID() != peds[OffsetID]) {
				ShotAtPed(peds[OffsetID]);
			}
		}
		delete peds;
	}
}

void PlayerOptions::AimbotPlayer()
{
	if (PED::IS_PED_SHOOTING(NULL)) {
		for (int i = 0; i < MAX_PLAYERS; i++) {
			Player playerhandle = NULL;// NOT IMPLEMENTES
			break;
		}
	}
}


void PlayerOptions::playerinfo()
{
}

void PlayerOptions::StealOutfit()
{
	Ped myped = PLAYER::PLAYER_PED_ID();
	Ped theirped = PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer);

	for (int i = 0; i < 12; i++) {
		PED::SET_PED_COMPONENT_VARIATION(myped, i, PED::GET_PED_DRAWABLE_VARIATION(theirped, i),
			PED::GET_PED_TEXTURE_VARIATION(theirped, i),
			PED::GET_PED_PALETTE_VARIATION(theirped, i));
		WAIT(1);
	}
}

void PlayerOptions::Godmode(bool toggle, Player ped, Player player)
{
	ENTITY::SET_ENTITY_INVINCIBLE(player, toggle);
	ENTITY::SET_ENTITY_PROOFS(ped, toggle, toggle, toggle, toggle, toggle, toggle, toggle, toggle);
	PED::SET_PED_CAN_RAGDOLL(ped, !toggle);
	PED::SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(ped, !toggle);
}

void PlayerOptions::CleanPed(Player ped)
{
	PED::CLEAR_PED_BLOOD_DAMAGE(ped);
	PED::RESET_PED_VISIBLE_DAMAGE(ped);
}

void PlayerOptions::GhostMode(bool toggle, Player ped)
{
	ENTITY::SET_ENTITY_VISIBLE(ped, !toggle, 0);
}

void PlayerOptions::SuperJump(Player player)
{
	GAMEPLAY::SET_SUPER_JUMP_THIS_FRAME(player);
}

void PlayerOptions::FastRun(Player player)
{
	PLAYER::SET_RUN_SPRINT_MULTIPLIER_FOR_PLAYER(player, 1.49f);
}

void PlayerOptions::UnlimitedAbility(Player player)
{
	PLAYER::SPECIAL_ABILITY_FILL_METER(player, 1);
}

void PlayerOptions::NeverWated(Player player)
{
	PLAYER::CLEAR_PLAYER_WANTED_LEVEL(player);
}

void PlayerOptions::FastSwin(Player player)
{
	PLAYER::SET_SWIM_MULTIPLIER_FOR_PLAYER(player, 1.49f);
}

void PlayerOptions::Griefing::fireloop()
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), true);
	FIRE::ADD_EXPLOSION(coords.x, coords.y, coords.z - 2, eExplosionType::ExplosionTypeFlame, 12, true, false, false);
}

void PlayerOptions::Griefing::waterloop()
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), true);
	FIRE::ADD_EXPLOSION(coords.x, coords.y, coords.z - 2, eExplosionType::ExplosionTypeWaterHydrant,5, true, false, false);
}

void PlayerOptions::Griefing::CagePlayer()
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), true);
	OBJECT::CREATE_OBJECT(959275690, coords.x, coords.y, coords.z - 1.0f, true, false, false);
}

void PlayerOptions::Griefing::AirstrikePlayer()
{
	Vector3 coords = ENTITY::GET_ENTITY_COORDS(PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), true);
	Hash airStrike = GAMEPLAY::GET_HASH_KEY("WEAPON_AIRSTRIKE_ROCKET");
	WEAPON::REQUEST_WEAPON_ASSET(airStrike, 31, false);
	while (!WEAPON::HAS_WEAPON_ASSET_LOADED(airStrike)) WAIT(0);

	GAMEPLAY::SHOOT_SINGLE_BULLET_BETWEEN_COORDS(coords.x, coords.y, coords.z + 30.f, coords.x, coords.y, coords.z, 250, true, airStrike, PLAYER::PLAYER_PED_ID(), true, false, 0xbf800000);
}

void PlayerOptions::Griefing::attachtoplayer()
{
	if (PLAYER::PLAYER_ID() != PLAYER::PLAYER_PED_ID()) {
		ENTITY::ATTACH_ENTITY_TO_ENTITY(PLAYER::PLAYER_PED_ID(), PLAYER::GET_PLAYER_PED_SCRIPT_INDEX(Routine::selectedPlayer), 0, 0.0f, 0.0f, 0.0f,0.0f, 0.0f, 0.0f, true, true, false, true, 2, true);
	}
}

void PlayerOptions::Griefing::detachfromplayer()
{
	ENTITY::DETACH_ENTITY(PLAYER::PLAYER_PED_ID(), true, true);
}

// FIX HERE
void PlayerOptions::noClip()
{
	Ped playerPed = PLAYER::PLAYER_PED_ID();
	Vector3 pos = ENTITY::GET_ENTITY_COORDS(playerPed, false);
	const float five = 0.5f;
	if (GetAsyncKeyState(0x57) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 268)) { //S
		Vector2 Vec;
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		Vec.x = five * sin(GTAmath::DegreeToradian(heading)) * -1.0;
		Vec.y = five * cos(GTAmath::DegreeToradian(heading));
		ENTITY::SET_ENTITY_HEADING(playerPed, heading);
		pos.x -= Vec.x;
		pos.y -= Vec.y;
		ENTITY::SET_ENTITY_COORDS_NO_OFFSET(playerPed, pos.x, pos.y, pos.z, 0, 0, 0);
	}

	if (GetAsyncKeyState(0x53) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 269)) { //W
		Vector2 Vec;
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		Vec.x = five * sin(GTAmath::DegreeToradian(heading)) * -1.0;
		Vec.y = five * cos(GTAmath::DegreeToradian(heading));
		ENTITY::SET_ENTITY_HEADING(playerPed, heading);
		pos.x += Vec.x;
		pos.y += Vec.y;
		ENTITY::SET_ENTITY_COORDS_NO_OFFSET(playerPed, pos.x, pos.y, pos.z, 0, 0, 0);
	}

	if (GetAsyncKeyState(0x41)) {
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		ENTITY::SET_ENTITY_HEADING(playerPed, heading + five);
	}

	if (GetAsyncKeyState(0x44)) {
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		ENTITY::SET_ENTITY_HEADING(playerPed, heading - five);
	}

	if (GetAsyncKeyState(VK_CONTROL)) {
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		ENTITY::SET_ENTITY_HEADING(playerPed, heading);
		pos.z -= five;
		ENTITY::SET_ENTITY_COORDS_NO_OFFSET(playerPed, pos.x, pos.y, pos.z, 0, 0, 0);
	}

	if (GetAsyncKeyState(VK_SHIFT)) {
		float heading = ENTITY::GET_ENTITY_HEADING(playerPed);
		ENTITY::SET_ENTITY_HEADING(playerPed, heading);
		pos.z += five;
		ENTITY::SET_ENTITY_COORDS_NO_OFFSET(playerPed, pos.x, pos.y, pos.z, 0, 0, 0);
	}

}

void PlayerOptions::FlyPlayer()
{
	Ped PlayerPed = PLAYER::PLAYER_PED_ID();
	Routine::godmode = true;
	WEAPON::GIVE_DELAYED_WEAPON_TO_PED(PlayerPed, 0xFBAB5776, 1, 0);
	PED::SET_PED_TO_RAGDOLL_WITH_FALL(PlayerPed, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0);

	if (ENTITY::IS_ENTITY_IN_AIR(PlayerPed) && !PED::IS_PED_RAGDOLL(PlayerPed)) {
		if (GetAsyncKeyState(0x53)) // S
			ENTITY::APPLY_FORCE_TO_ENTITY(PlayerPed, 1, 3, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1);
		if (GetAsyncKeyState(0x57)) // W
			ENTITY::APPLY_FORCE_TO_ENTITY(PlayerPed, 1, 3, 6, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1);
		if (GetAsyncKeyState(VK_SHIFT))
			ENTITY::APPLY_FORCE_TO_ENTITY(PlayerPed, 1, 6, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1);
		if (GetAsyncKeyState(VK_SPACE))
			ENTITY::APPLY_FORCE_TO_ENTITY(PlayerPed, 1, 9, 9, 9, 0, 0, 0, 0, 1, 1, 1, 0, 1);
	}
}

void PlayerOptions::Nightvision(bool toggle)
{
	GRAPHICS::SET_NIGHTVISION(toggle);
}

void PlayerOptions::thermalvision(bool toggle)
{
	GRAPHICS::SET_SEETHROUGH(toggle);
}

// FIX HERE
void PlayerOptions::DragonBreath()
{
	Vector3 Mouth = PED::GET_PED_BONE_COORDS(PLAYER::PLAYER_PED_ID(), 39317, 0.1f, 0.0f, 0.0f);
	FIRE::ADD_EXPLOSION(Mouth.x, Mouth.y, Mouth.z, eExplosionType::ExplosionTypeFlame,1.0f, true, false, false);
}

void PlayerOptions::tinyPlayer(bool toggle)
{
	PED::SET_PED_CONFIG_FLAG(PLAYER::PLAYER_PED_ID(), 223, toggle);
}
