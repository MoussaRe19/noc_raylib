#include "vec2.h"
#include "random.h"
#include <raymath.h>

Vector2 Vector2Random2D(void) {
	float angle = RandomFloat(0.0f, 2.0f * PI);
	return (Vector2){cosf(angle), sinf(angle)};
}

Vector2 Vector2SetMag(Vector2 v, float length) {
	return Vector2Scale(Vector2Normalize(v), length);
}

Vector2 Vector2DivideScalar(Vector2 v, float scalar) {
	if (scalar == 0.0f) return (Vector2){0.0f, 0.0f};
	return Vector2Scale(v, 1.0f / scalar);
}

// Project vector a onto vector b
Vector2 Vector2Project_Geometric(Vector2 a, Vector2 b) {
  // Step 1: Normalize vector b to create a unit vector (length = 1)
	Vector2 bHat = Vector2Normalize(b);

  // Step 2: Dot product gives the scalar length of 'a' projected onto unit
  // vector 'bHat' Math: |a| * cos(theta)
	float shadowLength = Vector2DotProduct(a, bHat);

  // Step 3: Scale the unit vector by the shadow length to get the full
  // projection vector
	return Vector2Scale(bHat, shadowLength);
}

Vector2 Vector2Project_Algebraic(Vector2 a, Vector2 b) {
  // Step 1: Compute b · b (equivalent to |b|^2, the squared length of b)
	float dotBB = Vector2DotProduct(b, b);

	// Step 2: Safety check to avoid division by zero if b is a zero-vector (0,
	// 0)
	if (dotBB == 0.0f) {
		return Vector2Zero();
	}

	// Step 3: Compute the scaling factor: (a · b) / (b · b)
	float scale = Vector2DotProduct(a, b) / dotBB;

	// Step 4: Scale the original (un-normalized) vector b directly
	return Vector2Scale(b, scale);
}

// Project point a onto the line from pos to b
Vector2 Vector2PointProject_Geometric(Vector2 pos, Vector2 a, Vector2 b) {
	Vector2 v1 = Vector2Subtract(a, pos);
	Vector2 v2 = Vector2Subtract(b, pos);

	v2 = Vector2Normalize(v2);
	float scale = Vector2DotProduct(v1, v2);
	v2 = Vector2Scale(v2, scale);
	v2 = Vector2Add(v2, pos);
	return v2;
}

Vector2 Vector2PointProject_Algebric(Vector2 pos, Vector2 a, Vector2 b) {
	Vector2 v1 = Vector2Subtract(a, pos);
	Vector2 v2 = Vector2Subtract(b, pos);

	float dotBB = Vector2DotProduct(v2, v2);

	if (dotBB == 0.0f) return (Vector2){0};

	float scale = Vector2DotProduct(v1, v2) / dotBB;
	v2 = Vector2Scale(v2, scale);
	return Vector2Add(v2, pos);
}
