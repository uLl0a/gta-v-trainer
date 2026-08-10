#pragma once
#include "../Natives/types.h"

namespace GTAmath {
	Vector3 Addvector(Vector3 vector1, Vector3 vector2);
	Vector3 Multiplyvector(Vector3 vector1, float increment);
	double  DegreeToradian(double n);
	Vector3 RotateToDirection(Vector3 rot);
	float   lenght(float x,float y, float z);
	Vector3 Normalize(Vector3 vec);
};
