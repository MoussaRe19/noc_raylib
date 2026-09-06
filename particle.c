#include "particle.h"
#include <raylib.h>

Particle Particle_Create(float x, float y, float mass, int id,
						 const Palette* palette) {
	Particle p;
	p.pos = (Vector2){x, y};
	p.vel = Vector2Scale(Vector2Random2D(), RandomFloat(0.1f, 1.0f));
	p.acc = (Vector2){0, 0};
	p.mass = mass;
	p.r = sqrtf(mass) * 3.2f;
	p.id = id;
	p.color = RandomColor(palette);
	p.lifetime = PARTICLE_LIFETIME;
	return p;
}

void Particle_applyForce(Particle* p, Vector2 force) {
	force = Vector2DivideScalar(force, p->mass);
	p->acc = Vector2Add(p->acc, force);
}

void Particle_Update(Particle* p) {
	p->vel = Vector2Add(p->vel, p->acc);
	p->pos = Vector2Add(p->pos, p->vel);
	p->acc = (Vector2){0, 0};

	if (p->lifetime > 0) {
		p->lifetime -= PARTICLE_LIFETIME_DECAYRATE;
		if (p->lifetime < 0) p->lifetime = 0;
	}
}

// Collisoin Detection and Resolution
void Particle_collide(Particle* p1, Particle* p2) {
	Vector2 impactVector = Vector2Subtract(p2->pos, p1->pos);
	float   d = Vector2Length(impactVector);
	if (d < p1->r + p2->r) {
		// Push the particles out so that they are not overlapping
		float   overlap = d - (p1->r + p2->r);
		Vector2 dir = Vector2SetMag(impactVector, overlap * 0.5f);
		p1->pos = Vector2Add(p1->pos, dir);
		p2->pos = Vector2Subtract(p2->pos, dir);

		// Correct the distance
		d = p1->r + p2->r;
		impactVector = Vector2SetMag(impactVector, d);

		float   mSum = p1->mass + p2->mass;
		Vector2 vDiff = Vector2Subtract(p2->vel, p1->vel);

		// Particle A
		float   num = Vector2DotProduct(vDiff, impactVector);
		float   den = mSum * d * d;
		Vector2 deltaVA =
			Vector2Scale(impactVector, (2.0f * p2->mass * num) / den);
		p1->vel = Vector2Add(p1->vel, deltaVA);

		// Particle B
		Vector2 deltaVB =
			Vector2Scale(impactVector, (-2.0f * p1->mass * num) / den);
		p2->vel = Vector2Add(p2->vel, deltaVB);
	}
}

void edges_bouncing(Particle* p, int screenWidth, int screenHeight) {
	// Use a tiny epsilon (0.001f) inside the boundary edge to prevent
	// exact-boundary rejection
	float max_x = (float)screenWidth - p->r - 0.001f;
	float min_x = p->r + 0.001f;
	float max_y = (float)screenHeight - p->r - 0.001f;
	float min_y = p->r + 0.001f;

	if (p->pos.y >= max_y) {
		p->pos.y = max_y;
		p->vel.y *= -1.0f;
	} else if (p->pos.y <= min_y) {
		p->pos.y = min_y;
		p->vel.y *= -1.0f;
	}

	if (p->pos.x >= max_x) {
		p->pos.x = max_x;
		p->vel.x *= -1.0f;
	} else if (p->pos.x <= min_x) {
		p->pos.x = min_x;
		p->vel.x *= -1.0f;
	}
}

void particle_Draw(const Particle* p) {
	DrawCircleV(p->pos, p->r, p->color);
}

bool Particle_finished(Particle* p) {
	return p->lifetime <= 0;
}

Emitter Emitter_Create(float x, float y) {
	Emitter e;
	e.pos.x = x;
	e.pos.y = y;
	e.activeCount = 0;
	e.particle_id_counter = 0;
	return e;
}

void Emitter_Emit(Emitter* e, int num) {
	for (int k = 0; k < num; k++) {
		if (e->activeCount < MAX_PARTICLES) {
			float mass = RandomFloat(4.0f, 8.0f);
			e->particles[e->activeCount] = Particle_Create(
				e->pos.x, e->pos.x, mass, e->particle_id_counter++, &palette);
			e->activeCount++;
		}
	}
}