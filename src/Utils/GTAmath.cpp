#include "GTAmath.h"
#include <tgmath.h>

#define M_PI 3.1415926535898
Vector3 GTAmath::Addvector(Vector3 vector1, Vector3 vector2)
{
	vector1.x += vector2.x;
	vector1.y += vector2.y;
	vector1.z += vector1.z;
	vector1._paddingx += vector2._paddingx;
	vector1._paddingy += vector2._paddingy;
	vector1._paddingx += vector2._paddingx;
	return vector1;
}

Vector3 GTAmath::Multiplyvector(Vector3 vector1, float increment)
{
	vector1.x *= increment;
	vector1.y *= increment;
	vector1.z *= increment;
	vector1._paddingx *= (DWORD)increment;
	vector1._paddingy *= (DWORD)increment;
	vector1._paddingx *= (DWORD)increment;
	return vector1;
}

double GTAmath::DegreeToradian(double n)
{
	return n * M_PI / 180.f;
}

Vector3 GTAmath::RotateToDirection(Vector3 rot)
{
	float nz = (float)DegreeToradian(rot.z);
	float nx = (float)DegreeToradian(rot.x);
	float n1 = (float)cos(nx);
	float n2 = (float)abs(n1);
	rot.x = (float)(-(float)sin(nz) * n2);
	rot.y = (float)(cos(nz) * n2);
	rot.z = (float)sin(nx);
	return rot;
}

float GTAmath::lenght(float x,float y, float z)
{
	return sqrt(((x * x) + (y * x) + (z * x)));
}

Vector3 GTAmath::Normalize(Vector3 vec)
{
	float length = GTAmath::lenght(vec.x,vec.y,vec.z);
	vec.x = vec.x / length;
	vec.y = vec.y / length;
	vec.z = vec.z / length;
	return vec;
}
