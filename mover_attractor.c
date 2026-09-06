#include "mover_attractor.h"
#include "vec2.h"

Mover Mover_Create(float x, float y, float mass) {
	Mover m;
	m.pos = (Vector2){x, y};
	// m.vel = (Vector2){0, 0};
	m.vel = Vector2Random2D();
	m.vel = Vector2Scale(m.vel, 5.0f);
	m.acc = (Vector2){0, 0};
	m.mass = mass;
	m.r = sqrtf(m.mass) * 2;
	m.angle = 0.0f;
	m.angleV = 0.02f;
	m.angleA = 0.0f;
	return m;
}

Attractor Attractor_Create(float x, float y, float mass) {
	Attractor a;
	a.pos = (Vector2){x, y};
	a.mass = mass;
	a.r = sqrtf(a.mass) * 2;
	return a;
}

void Mover_applyForce(Mover* m, Vector2 force) {
	force = Vector2DivideScalar(force, m->mass);
	m->acc = Vector2Add(m->acc, force);
}

void Mover_Update(Mover* m) {
	m->vel = Vector2Add(m->vel, m->acc);

	// m->vel = Vector2ClampValue(m->vel, 0.0f, 5.0f);

	m->pos = Vector2Add(m->pos, m->vel);

	// m->angleA = m->acc.x / 50.0f;

	// m->angleV += m->angleA;
	// m->angle += m->angleV;

	float heading = Vector2Angle((Vector2){1.0f, 0.0f}, m->vel);
	m->angle = heading;

	m->acc = (Vector2){0, 0};
}

void Attractor_Attract(Attractor* a, Mover* m) {
	Vector2 force = Vector2Subtract(a->pos, m->pos);
	float   distanceSq = Clamp(Vector2LengthSqr(force), 100.0f, 1000.0f);
	float   G = 5.0f;
	float   strength = G * (a->mass * m->mass) / distanceSq;
	force = Vector2SetMag(force, strength);
	Mover_applyForce(m, force);
}

void Mover_Draw(const Mover* m) {
	// DrawCircleV(m->pos, m->r, (Color){255, 255, 255, 150});
	rlPushMatrix();
	{
		rlTranslatef(m->pos.x, m->pos.y, 0.0f);

		rlRotatef(m->angle * RAD2DEG, 0.0f, 0.0f, 1.0f);
		DrawTriangle((Vector2){-m->r, -m->r / 2.0f}, (Vector2){-m->r, m->r / 2},
					 (Vector2){m->r, 0.0f}, (Color){255, 255, 255, 150});

		// Circle outline (stroke)
		// DrawCircleLinesV((Vector2){0, 0}, m->r, WHITE);
		// DrawLineEx((Vector2){0, 0}, (Vector2){m->r, 0}, 2.0f, WHITE);
	}
	rlPopMatrix();
}

void Attractor_Draw(const Attractor* a) {
	DrawCircleV(a->pos, a->r, RED);
}
