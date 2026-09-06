#include "common.h"
#include "vec2.h"
#include "random.h"

#define MAX_PARTICLES 20
#define PARTICLE_LIFETIME 255
#define PARTICLE_LIFETIME_DECAYRATE 0
static Palette palette = {.len = 10,
						  .arr = {
							  {11, 106, 136},
							  {45, 197, 244},
							  {112, 50, 126},
							  {146, 83, 161},
							  {164, 41, 99},
							  {236, 1, 90},
							  {240, 99, 164},
							  {241, 97, 100},
							  {248, 158, 79},
							  {252, 238, 33},
						  }};

typedef struct {
	Vector2 pos;
	Vector2 vel;
	Vector2 acc;
	float   mass;
	int     id;
	float   r;
	Color   color;
	int     lifetime;
} Particle;

typedef struct {
	Vector2  pos;
	int      activeCount;
	Particle particles[MAX_PARTICLES];
	int      particle_id_counter;
} Emitter;

Particle Particle_Create(float x, float y, float mass, int id,
						 const Palette* palette);
void     Particle_applyForce(Particle* p, Vector2 force);
void     Particle_Update(Particle* p);

static inline bool Particle_ShouldResolveCollision(const Particle* a,
												   const Particle* b) {
	if (a->r != b->r) {
		return a->r > b->r; // Larger search-radius particle owns the resolution
	}
	return a->id < b->id; // Strict tie-breaker when radii are identical
}

// Collisoin Detection and Resolution
void Particle_collide(Particle* p1, Particle* p2);

void edges_bouncing(Particle* p, int screenWidth, int screenHeight);

void    particle_Draw(const Particle* p);
bool    Particle_finished(Particle* p);
Emitter Emitter_Create(float x, float y);
void    Emitter_Emit(Emitter* e, int num);