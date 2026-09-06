#include "common.h"

#define MAX_POINTS 20
typedef struct {
	Vector2 start;
	Vector2 end;
	float   raduis;
} Path;

typedef struct {
	Vector2* points;
	int      count;
	float    raduis;
} ComplexPath;

Path         Path_Create(float x1, float y1, float x2, float y2);
ComplexPath* ComplexPath_Create();

void ComplexPath_Destroy(ComplexPath* cp);
void add_point_to_cp(ComplexPath* cp, float x, float y);

void ComplexPath_Draw(const ComplexPath* cp);

void Path_Draw(const Path* p);
