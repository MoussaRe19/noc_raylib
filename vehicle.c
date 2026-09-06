#include "vehicle.h"
#include "vec2.h"
#include "random.h"
#include "world.h"
#include <float.h>
#include <raylib.h>
#include <raymath.h>

Vehicle Vehicle_Create(float x, float y) {
	Vehicle v;
	v.pos = (Vector2){x, y};
	v.vel = (Vector2){1.0f, 0};
	v.vel = Vector2Scale(Vector2Random2D(), RandomFloat(0.5f, 2.5f));
	v.acc = (Vector2){0, 0};
	v.maxSpeed = 2.0f;
	v.maxForce = 0.7f;
	// v.maxSpeed = RandomFloat(2.0f, 4.0f);

	v.pathLookAhead = 0.25f;
	v.r = 26.0f;

	v.wanderTheta = PI / 2.0f;
	v.wanderTarget = Vector2Zero();
	v.wanderTargetInit = false;

	return v;
}

void Vehicle_applyForce(Vehicle* v, Vector2 force) {
	v->acc = Vector2Add(v->acc, force);
}

// Steering = desiredVelocity - velocity;
Vector2 Vehicle_seek(Vehicle* v, Vector2 target, bool arrival, const World* w) {
	Vector2 force = World_WrappedDelta(w, v->pos, target);
	float   desiredSpeed = v->maxSpeed;

	if (arrival) {
		float slowRadius = 100.0f;
		float distance = Vector2Length(force);
		if (distance < slowRadius) {
			desiredSpeed = Remap(distance, 0.0f, slowRadius, 0.0f, v->maxSpeed);
		}
	}

	force = Vector2SetMag(force, desiredSpeed);
	force = Vector2Subtract(force, v->vel);
	force = Vector2ClampValue(force, 0.0f, v->maxForce);
	return force;
}

Vector2 Vehicle_flee(Vehicle* v, Vector2 target, const World* w) {
	return Vector2Scale(Vehicle_seek(v, target, false, w), -1.0f);
}

Vector2 Vehicle_predictFuturePosition(const Vehicle* v, const Vehicle* t,
									  float        maxLookaheadFrames,
									  const World* w) {
	float distance = Vector2Length(World_WrappedDelta(w, v->pos, t->pos));

	float lookahead = (v->maxSpeed > 0.0001f) ? (distance / v->maxSpeed) : 0.0f;
	if (lookahead > maxLookaheadFrames) lookahead = maxLookaheadFrames;

	Vector2 prediction = Vector2Scale(t->vel, lookahead);
	return Vector2Add(t->pos, prediction);
}

Vector2 Vehicle_pursue(Vehicle* v, Vehicle* t, Vector2* outPredictedPos,
					   const World* w) {
	const float maxLookaheadFrames = 30.0f; // tune to taste
	Vector2     targetPos =
		Vehicle_predictFuturePosition(v, t, maxLookaheadFrames, w);

	if (outPredictedPos) *outPredictedPos = targetPos;

	return Vehicle_seek(v, targetPos, false, w);
}

Vector2 Vehicle_evade(Vehicle* v, Vehicle* t, Vector2* outPredictedPos,
					  const World* w) {
	return Vector2Scale(Vehicle_pursue(v, t, outPredictedPos, w), -1.0f);
}

Vector2 Vehicle_arrive(Vehicle* v, Vector2 target, const World* w) {
	return Vehicle_seek(v, target, true, w);
}

const WanderConfig WANDER_POLAR_DEFAULT = {
	.distance = 300.0f, .radius = 30.0f, .displace = 0.3f};

Vector2 Vehicle_wanderPolar(Vehicle* v, const WanderConfig* config,
							WanderDebugInfo* outDebug, const World* w) {

	WanderConfig cfg = config ? *config : WANDER_POLAR_DEFAULT;

	// 1. Project wander circle center ahead of vehicle
	Vector2 circleCenter =
		Vector2Add(v->pos, Vector2SetMag(v->vel, cfg.distance));

	// 2. Compute absolute target angle relative to velocity heading
	float heading = Vector2Angle((Vector2){1.0f, 0.0f}, v->vel);
	float theta = v->wanderTheta + heading;

	// 3. Project target onto circle perimeter
	Vector2 target = (Vector2){circleCenter.x + cfg.radius * cosf(theta),
							   circleCenter.y + cfg.radius * sinf(theta)};

	// 4. Canonical wander force: raw displacement capped to maxForce
	Vector2 steer = World_WrappedDelta(w, v->pos, target);
	steer = Vector2SetMag(steer, v->maxForce);

	// 5. Displace theta for next frame
	v->wanderTheta *= 0.98f;  // gentle pull back toward 0 each frame, before the random step
	v->wanderTheta += RandomFloat(-cfg.displace, cfg.displace);

	// 6. Debug output, wrapped so it renders correctly on-screen
	if (outDebug) {
		outDebug->circleCenter = World_WrapPositionForDisplay(w, circleCenter);
		outDebug->targetPoint = World_WrapPositionForDisplay(w, target);
		outDebug->radius = cfg.radius;
	}

	return steer;
}

// vehicle.c
const WanderDisplacementConfig WANDER_DISPLACEMENT_DEFAULT = {
	.distance = 200.0f, .radius = 50.0f, .offset = 32.0f};

Vector2 Vehicle_wanderDisplacement(Vehicle*                        v,
								   const WanderDisplacementConfig* config,
								   WanderDebugInfo* outDebug, const World* w) {

	WanderDisplacementConfig cfg =
		config ? *config : WANDER_DISPLACEMENT_DEFAULT;

	// 1. Project wander circle center ahead of vehicle
	Vector2 circleCenter =
		Vector2Add(v->pos, Vector2SetMag(v->vel, cfg.distance));

	if (!v->wanderTargetInit) {
		v->wanderTarget = Vector2Add(circleCenter, (Vector2){cfg.radius, 0.0f});
		v->wanderTargetInit = true;
	}

	// 2. Random displacement step on the target
	Vector2 randomStep = Vector2SetMag(Vector2Random2D(), cfg.offset * 0.2f);
	v->wanderTarget = Vector2Add(v->wanderTarget, randomStep);

	// 3. Re-constrain target onto the circle perimeter (wrap-aware)
	Vector2 toTarget = World_WrappedDelta(w, circleCenter, v->wanderTarget);
	toTarget = Vector2SetMag(toTarget, cfg.radius);
	v->wanderTarget = Vector2Add(circleCenter, toTarget);

	// 4. Canonical wander force: raw displacement capped to maxForce (NOT seek)
	Vector2 steer = World_WrappedDelta(w, v->pos, v->wanderTarget);
	steer = Vector2SetMag(steer, v->maxForce);

	// 5. Debug output, wrapped so it renders correctly on-screen
	if (outDebug) {
		outDebug->circleCenter = World_WrapPositionForDisplay(w, circleCenter);
		outDebug->targetPoint =
			World_WrapPositionForDisplay(w, v->wanderTarget);
		outDebug->radius = cfg.radius;
	}
	return steer;
}

// One line path
Vector2 Vehicle_follow_path(Vehicle* v, const Path* path,
							Vector2* position_to_seek, Vector2* future_location,
							const World* w) {
	// Vector2 futurePos = Vector2Add(
	// 	v->pos,
	// 	Vector2Scale(v->vel,
	// 				 20.0f)); // prediction horizon, unrelated to lookahead

	float       speed = Vector2Length(v->vel);
	const float predictDistance = 20.0f; // now a distance, not a frame count
	Vector2     futurePos = v->pos;
	if (speed > 0.0001f) {
		futurePos =
			Vector2Add(v->pos, Vector2Scale(v->vel, predictDistance / speed));
	}

	Vector2 proj =
		Vector2PointProject_Algebric(path->start, futurePos, path->end);
	float distance = Vector2Distance(futurePos, proj);

	*future_location = futurePos;

	if (distance > path->raduis) {
		Vector2 pathDir =
			Vector2Normalize(Vector2Subtract(path->end, path->start));

		float       speed = Vector2Length(v->vel);
		const float lookAheadGain =
			6.0f; // tunable: how far ahead per unit speed
		float lookAhead =
			path->raduis +
			speed * lookAheadGain; // floor = path->raduis, grows with speed

		Vector2 target = Vector2Add(proj, Vector2Scale(pathDir, lookAhead));
		*position_to_seek = target;
		return Vehicle_seek(v, target, false, w);
	}

	return (Vector2){0.0f, 0.0f};
}

// Multi-Segment (Complex Path)
Vector2 Vehicle_follow_cp(Vehicle* v, const ComplexPath* path,
						  Vector2* position_to_seek, Vector2* future_location,
						  const World* w) {
	const float predictDistance = 30.0f;
	float       speed = Vector2Length(v->vel);
	Vector2     futurePos = v->pos;
	if (speed > 0.0f) {
		futurePos =
			Vector2Add(v->pos, Vector2Scale(v->vel, predictDistance / speed));
	}
	*future_location = futurePos;

	float   bestDist = FLT_MAX;
	Vector2 bestNormal = Vector2Zero();
	Vector2 bestDir = Vector2Zero();

	for (int i = 0; i < path->count; i++) {
		Vector2 a = path->points[i];
		Vector2 b = path->points[(i + 1) % path->count];
		Vector2 c =
			path->points[(i + 2) % path->count]; // Next segment endpoint

		Vector2 ap = Vector2Subtract(futurePos, a);
		Vector2 ab = Vector2Subtract(b, a);
		float   abLenSq = Vector2DotProduct(ab, ab);

		Vector2 normal;
		Vector2 dir;

		if (abLenSq == 0.0f) {
			normal = a;
			dir = Vector2Zero();
		} else {
			float t = Vector2DotProduct(ap, ab) / abLenSq;

			if (t > 1.0f) {
				// Projection falls past point B: snap normal to B, look ahead
				// into segment B -> C
				normal = b;
				dir = Vector2Normalize(Vector2Subtract(c, b));
			} else if (t < 0.0f) {
				// Projection is before point A: snap normal to A
				normal = a;
				dir = Vector2Normalize(ab);
			} else {
				// Projection is within segment A -> B
				normal = Vector2Add(a, Vector2Scale(ab, t));
				dir = Vector2Normalize(ab);
			}
		}

		float dist = Vector2Distance(futurePos, normal);

		if (dist < bestDist) {
			bestDist = dist;
			bestNormal = normal;
			bestDir = dir;
		}
	}

	*position_to_seek = bestNormal; // Always assign a valid fallback pointer

	if (bestDist > path->raduis) {
		const float lookAheadGain = 6.0f;
		float       lookAhead = path->raduis + speed * lookAheadGain;

		Vector2 target =
			Vector2Add(bestNormal, Vector2Scale(bestDir, lookAhead));
		*position_to_seek = target;
		return Vehicle_seek(v, target, false, w);
	}

	return Vector2Zero();
}

void Vehicle_edges_bouncing(Vehicle* v, const World* w) {
	if (v->pos.y >= w->height - v->r) {
		v->pos.y = w->height - v->r;
		v->vel.y *= -1.0f;
	} else if (v->pos.y <= v->r) {
		v->pos.y = v->r;
		v->vel.y *= -1.0f;
	}

	if (v->pos.x >= w->width - v->r) {
		v->pos.x = w->width - v->r;
		v->vel.x *= -1.0f;
	} else if (v->pos.x <= v->r) {
		v->pos.x = v->r;
		v->vel.x *= -1.0f;
	}
}

void Vehicle_edges_wrapAround(Vehicle* v, const World* w) {
	if (v->pos.x > w->width) v->pos.x = 0;
	if (v->pos.x < 0) v->pos.x = w->width;
	if (v->pos.y > w->height) v->pos.y = 0;
	if (v->pos.y < 0) v->pos.y = w->height;
}

void Vehicle_edges(Vehicle* v, const World* w) {
	if (w->isWrapped) {
		Vehicle_edges_wrapAround(v, w);
	} else {
		Vehicle_edges_bouncing(v, w);
	}
}

void Vehicle_Update(Vehicle* v) {
	// Vector2 mouse = GetMousePosition();
	// v->acc = Vector2Subtract(mouse, v->pos);

	// v->acc = Vector2SetMag(v->acc, 0.1f);

	v->vel = Vector2Add(v->vel, v->acc);

	v->vel = Vector2ClampValue(v->vel, 0.0f, v->maxSpeed);

	v->pos = Vector2Add(v->pos, v->vel);
	v->acc = (Vector2){0, 0};
}

void Vehicle_Draw(const Vehicle* v, Color c) {
	// DrawCircleV(v->pos, v->r, ColorFromHexStr("#f3fb12ff", 255));
	rlPushMatrix();
	{
		rlTranslatef(v->pos.x, v->pos.y, 0.0f);

		float heading = Vector2Angle((Vector2){1.0f, 0.0f}, v->vel);

		rlRotatef(heading * RAD2DEG, 0.0f, 0.0f, 1.0f);
		DrawTriangle((Vector2){-v->r, -v->r / 2.0f},
					 (Vector2){-v->r, v->r / 2.0f}, (Vector2){v->r, 0.0f}, c);
	}
	rlPopMatrix();
}

void Vehicle_Pursuit_DebugDraw(Vector2 predictedPosRaw, Vector2 targetPos,
							   Color c, const World* w) {
	Vector2 dir = World_WrappedDelta(w, targetPos, predictedPosRaw);
	Vector2 predictedPos =
		World_WrapPositionForDisplay(w, Vector2Add(targetPos, dir));
	float len = Vector2Length(dir);

	if (len > 1.0f) {
		Vector2 step = Vector2Scale(dir, 1.0f / len);
		float   dash = 8.0f, gap = 6.0f;
		float   t = 0.0f;

		while (t < len) {
			float t2 = t + dash;
			if (t2 > len) t2 = len;

			Vector2 p1 = World_WrapPositionForDisplay(
				w, Vector2Add(targetPos, Vector2Scale(step, t)));
			Vector2 p2 = World_WrapPositionForDisplay(
				w, Vector2Add(targetPos, Vector2Scale(step, t2)));

			/* Skip drawing if this specific dash straddles a screen boundary */
			if (Vector2Distance(p1, p2) < dash * 2.0f) {
				DrawLineEx(p1, p2, 1.5f, Fade(c, 0.5f));
			}

			t += dash + gap;
		}
	}

	DrawCircleV(predictedPos, 10.0f, Fade(c, 0.35f));
	DrawCircleLines((int)predictedPos.x, (int)predictedPos.y, 10.0f, c);
}

void Vehicle_RespawnRandom(Vehicle* v, const World* w) {

	v->pos.x = RandomFloat(v->r, w->width - v->r);
	v->pos.y = RandomFloat(v->r, w->height - v->r);

	Vector2 dir = Vector2Random2D();
	v->vel = Vector2Scale(dir, v->maxSpeed);
	v->acc = (Vector2){0.0f, 0.0f};

	/* Reset wander state flags */
	v->wanderTargetInit = false;
	v->wanderTheta = RandomFloat(0.0f, TWO_PI);
}

void Vehicle_Arrive_DebugDraw(Vector2 target, float slowRadius, Color c,
							  const World* w) {
	Vector2 displayTarget = World_WrapPositionForDisplay(w, target);
	DrawCircleLines((int)displayTarget.x, (int)displayTarget.y, slowRadius,
					Fade(c, 0.4f));
	DrawCircleV(displayTarget, 6.0f, c);
}

void Vehicle_Wander_DebugDraw(const Vehicle* v, const WanderDebugInfo* debug,
                              Color c, const World* w) {
    if (!debug) return;

    Vector2 vPos = World_WrapPositionForDisplay(w, v->pos);

    bool centerVisible = Vector2Distance(vPos, debug->circleCenter) < w->width * 0.5f;
    bool targetVisible = Vector2Distance(vPos, debug->targetPoint) < w->width * 0.5f;

    Color ringColor   = Fade(SKYBLUE, 0.55f);
    Color connLine    = Fade(c, 0.35f);
    Color targetLine  = Fade(RAYWHITE, 0.35f);
    Color targetColor = Fade(GOLD, 0.9f);

    if (centerVisible) {
        DrawLineV(vPos, debug->circleCenter, connLine);
        DrawCircleLinesV(debug->circleCenter, debug->radius, ringColor);
        DrawCircleV(debug->circleCenter, 3.0f, Fade(ringColor, 0.9f)); // small anchor dot
    }

    if (targetVisible) {
        DrawLineV(vPos, debug->targetPoint, targetLine);
        DrawCircleV(debug->targetPoint, 5.0f, targetColor);
        DrawCircleLines((int)debug->targetPoint.x, (int)debug->targetPoint.y, 5.0f, Fade(BLACK, 0.4f));
    }
}