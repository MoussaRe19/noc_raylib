#include "common.h"

typedef struct {
	Vector2 pos;
	Vector2 vel;
	Vector2 acc;
	float   r;
	float   mass;
	float   angle;
	float   angleV;
	float   angleA;
} Mover;

typedef struct {
	Vector2 pos;
	float   mass;
	float   r;
} Attractor;

Attractor Attractor_Create(float x, float y, float mass);
void      applyForce(Mover* m, Vector2 force);
void      Mover_Update(Mover* m);
void      Attractor_Attract(Attractor* a, Mover* m);
void      Mover_Draw(const Mover* m);
void      Attractor_Draw(const Attractor* a);
