#ifndef NOC_WORLD_H
#define NOC_WORLD_H

#include "common.h"

typedef struct {
	float width;
	float height;
	bool  isWrapped;
} World;

World World_Create(float width, float height, bool isWrapped);

Vector2 World_WrappedDelta(const World* w, Vector2 from, Vector2 to);
float   World_WrappedDistance(const World* w, Vector2 from, Vector2 to);
Vector2 World_WrapPositionForDisplay(const World* w, Vector2 p);

#endif