#ifndef NOC_VEC2
#define NOC_VEC2

#include "common.h"

Vector2 Vector2Random2D(void);

Vector2 Vector2SetMag(Vector2 v, float length);

Vector2 Vector2DivideScalar(Vector2 v, float scalar);

Vector2 Vector2Project_Geometric(Vector2 a, Vector2 b);
Vector2 Vector2Project_Algebraic(Vector2 a, Vector2 b);
Vector2 Vector2PointProject_Geometric(Vector2 pos, Vector2 a, Vector2 b);
Vector2 Vector2PointProject_Algebric(Vector2 pos, Vector2 a, Vector2 b);

#endif