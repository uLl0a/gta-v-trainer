#include "Spawn.h"
#include "../Natives/Vehicles.h"
#include "../Menu/Menu.h"
#include "../Natives/enums.h"

void SpawnOptions::SpawnVehicle(Hash model, Player ped)
{
	if (STREAMING::IS_MODEL_VALID(model)) {
		Vehicle OldCar = 0;
		Vector3 OldVelocity;
		bool OldCarOn = false;
		bool OldCarBool = false;
		int oldRadio = AUDIO::GET_PLAYER_RADIO_STATION_INDEX();

		if (PED::IS_PED_IN_ANY_VEHICLE(ped, 0)) {
			OldCar = PED::GET_VEHICLE_PED_IS_IN(ped, 0);
			OldVelocity = ENTITY::GET_ENTITY_VELOCITY(OldCar);
			VEHICLE::GET_IS_VEHICLE_ENGINE_RUNNING(OldCar) ? OldCarOn = true : OldCarOn = false;
			OldCarBool = true;
		}

		STREAMING::REQUEST_MODEL(model);
		while (!STREAMING::HAS_MODEL_LOADED(model)) WAIT(0);
		Vector3 coords = ENTITY::GET_ENTITY_COORDS(ped, false);
		float heading = ENTITY::GET_ENTITY_HEADING(ped);
		Vehicle veh = VEHICLE::CREATE_VEHICLE(model, coords.x, coords.y, coords.z, heading, true, true);
        VEHICLE::SET_VEHICLE_ENGINE_ON(veh, true, true, true);
		//VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);

		ENTITY::SET_ENTITY_AS_MISSION_ENTITY(veh, 0, 1);

		if (OldCar && ENTITY::DOES_ENTITY_EXIST(OldCar)) {
			ENTITY::SET_ENTITY_VELOCITY(veh, OldVelocity.x, OldVelocity.y, OldVelocity.z);
			int MaxPedOnVehicle = VEHICLE::GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS(veh);

			for (int i = 0; i <= MaxPedOnVehicle; i++)
			{
				Ped tempPed = VEHICLE::GET_PED_IN_VEHICLE_SEAT(OldCar, i);
				if (ENTITY::DOES_ENTITY_EXIST(tempPed))
				{
					PED::SET_PED_INTO_VEHICLE(tempPed, veh, i);
				}
			}

			if (OldCar != NULL) {
				WAIT(45);
				for (int i = -1; i <= MaxPedOnVehicle; i++)
				{
					Ped tempPed = VEHICLE::GET_PED_IN_VEHICLE_SEAT(OldCar, i);
					if (ENTITY::DOES_ENTITY_EXIST(tempPed))
					{
						AI::TASK_LEAVE_ANY_VEHICLE(tempPed, 0, 0);
						AI::CLEAR_PED_TASKS_IMMEDIATELY(tempPed);
					}
				}
				WAIT(25);
				ENTITY::SET_ENTITY_COORDS(OldCar,32.2653f, 7683.5249f, 0.5696f, 0, 0, 0, 1);
				VEHICLE::DELETE_VEHICLE(&OldCar);
			
			}
			AUDIO::SET_RADIO_TO_STATION_INDEX(oldRadio);
			PED::SET_PED_INTO_VEHICLE(ped, veh, eVehicleSeat::VehicleSeatDriver);
		}
		
	}
}

Ped SpawnOptions::CreatePed(Hash ped, Vector3 coords, int ped_type, bool network_handle)
{
	if (STREAMING::IS_MODEL_IN_CDIMAGE(ped)) {
		if (STREAMING::IS_MODEL_VALID(ped)) {
			STREAMING::REQUEST_MODEL(ped);
			while (!STREAMING::HAS_MODEL_LOADED(ped)) WAIT(0);

			Ped NewPed = PED::CREATE_PED(ped_type, ped, coords.x, coords.y, coords.z, 0, network_handle, true);
			STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(ped);
			return NewPed;
		}
	}
	return -1;
}