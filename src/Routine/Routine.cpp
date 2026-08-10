#include "Routine.h"
#include "../Natives/natives.h"
#include "../scripts/Player.h"
#include "../Natives/enums.h"
#include "../scripts/Weapon.h"
#include "../scripts/Vehicle.h"
#include "../scripts/teleport.h"
#include "../Utils/keyboard.h"
#include "../scripts/World.h"
#include "../scripts/Miscellaneous.h"

bool Routine::godmode = false;
bool Routine::noclip = false;
bool Routine::ghostmode = false;
bool Routine::superjump = false;
bool Routine::fireammo = false;
bool Routine::explosiveammo = false;
bool Routine::explosivemele = false;
bool Routine::fastrun = false;
Player Routine::selectedPlayer = 0;
bool Routine::ulimitedability = false;
bool Routine::neverwanted = false;
bool Routine::fastswim = false;
bool Routine::noreload = false;
bool Routine::paint_random = false;
bool Routine::nightvision = false;
bool Routine::thermalvision = false;
bool Routine::airstrikegun = false;
bool Routine::tpweapon = false;
bool Routine::driftmode = false;
bool Routine::rapidfire = false;
bool Routine::ragdoll = false;
bool Routine::VehInvincible = false;
bool Routine::seatbelt = false;
bool Routine::flymode = false;
bool Routine::moneygun = false;
bool Routine::aimbotAI = false;
bool Routine::dragonbreath = false;
bool Routine::tinyPlayer = false;
bool Routine::fireloop = false;
bool Routine::waterloop = false;

void Routine::UpdateLoop()
{
	if(!ENTITY::IS_ENTITY_DEAD(PLAYER::PLAYER_PED_ID())){

		// Player Options
		godmode ? PlayerOptions::Godmode(true) : PlayerOptions::Godmode(false);
		ghostmode ? PlayerOptions::GhostMode(true) : PlayerOptions::GhostMode(false);
		superjump ? PlayerOptions::SuperJump() : NULL;
		fastrun ? PlayerOptions::FastRun() : NULL;
		//ragdoll ? PlayerOptions::NoRagdoll(true) : PlayerOptions::NoRagdoll(false);
		ulimitedability ? PlayerOptions::UnlimitedAbility() :NULL;
		noclip ? PlayerOptions::noClip() : NULL;
		flymode ? PlayerOptions::FlyPlayer() : NULL;
		neverwanted ? PlayerOptions::NeverWated() : NULL;
		fastswim ? PlayerOptions::FastSwin() : NULL;
		aimbotAI ? PlayerOptions::AimbotAI() : NULL;
		nightvision ? PlayerOptions::Nightvision(true) : PlayerOptions::Nightvision(false);
		thermalvision ? PlayerOptions::thermalvision(true) : PlayerOptions::thermalvision(false);
		dragonbreath ? PlayerOptions::DragonBreath() : NULL;
		//tinyPlayer ? PlayerOptions::tinyPlayer(true) : PlayerOptions::tinyPlayer(false);

		// Selected player Options
		fireloop ? PlayerOptions::Griefing::fireloop() : NULL;
		waterloop ? PlayerOptions::Griefing::waterloop() : NULL;

		// Vehicle Options
		paint_random ? VehicleOptions::PaintRandom() : NULL;
		VehInvincible ? VehicleOptions::Invincible(true) : VehicleOptions::Invincible(false);
		seatbelt ? VehicleOptions::Seatbelt(true) : VehicleOptions::Seatbelt(false);
		driftmode ? VehicleOptions::Driftmode() : NULL;


		// Weapon Options
		explosiveammo ? WeaponOptions::ExplosiveAmmo() : NULL;
		noreload ? WeaponOptions::NoReload() : NULL;
		fireammo ? WeaponOptions::FireAmmo() : NULL;
		//moneygun ? WeaponOptions::moneyGun() : NULL; Detectable
		explosivemele ? WeaponOptions::ExplosiveMele() : NULL;
		airstrikegun ? WeaponOptions::AirstrikeGun() : NULL;
		tpweapon ? WeaponOptions::TPweapon() : NULL;
		rapidfire ? WeaponOptions::Rapidfire() : NULL;

		// Teleport Options
		IsKeyPressed(VK_F12) ? TeleportOptions::teleport_to_marker(eBlipSprite::BlipSpriteWaypoint) : NULL;

		// Miscellaneous Options
		
	}
}




