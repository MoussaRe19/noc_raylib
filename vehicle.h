#ifndef NOC_VEHICLE_H
#define NOC_VEHICLE_H

#include "common.h"
#include "path.h"
#include "world.h"

typedef struct {
	Vector2 pos;
	Vector2 vel;
	Vector2 acc;
	float   maxSpeed;
	float   maxForce;
	float   pathLookAhead;
	float   r;

	float   wanderTheta;
	Vector2 wanderTarget;
	bool    wanderTargetInit;
} Vehicle;

Vehicle Vehicle_Create(float x, float y);
void    Vehicle_applyForce(Vehicle* v, Vector2 force);
void    Vehicle_Update(Vehicle* v);
void    Vehicle_Draw(const Vehicle* v, Color c);

// Streering = desiredVelocity - velocity;
Vector2 Vehicle_seek(Vehicle* v, Vector2 target, bool arrival, const World* w);
Vector2 Vehicle_flee(Vehicle* v, Vector2 target, const World* w);
Vector2 Vehicle_pursue(Vehicle* v, Vehicle* t, Vector2* outPredictedPos,
					   const World* w);
Vector2 Vehicle_evade(Vehicle* v, Vehicle* t, Vector2* outPredictedPos,
					  const World* w);
Vector2 Vehicle_arrive(Vehicle* v, Vector2 target, const World* w);

typedef struct {
	float distance;
	float radius;
	float displace;
} WanderConfig;

typedef struct {
	Vector2 circleCenter;
	Vector2 targetPoint;
	float   radius;
} WanderDebugInfo;

extern const WanderConfig WANDER_POLAR_DEFAULT;
Vector2 Vehicle_wanderPolar(Vehicle* v, const WanderConfig* config,
							WanderDebugInfo* outDebug, const World* w);

typedef struct {
	float distance;
	float radius;
	float offset;
} WanderDisplacementConfig;

extern const WanderDisplacementConfig WANDER_DISPLACEMENT_DEFAULT;

Vector2 Vehicle_wanderDisplacement(Vehicle*                        v,
								   const WanderDisplacementConfig* config,
								   WanderDebugInfo* outDebug, const World* w);

// Path following behaviors
Vector2 Vehicle_follow_path(Vehicle* v, const Path* path,
							Vector2* position_to_seek, Vector2* future_location,
							const World* w);

Vector2 Vehicle_follow_cp(Vehicle* v, const ComplexPath* path,
						  Vector2* position_to_seek, Vector2* future_location,
						  const World* w);

// Edge handling
void Vehicle_edges_bouncing(Vehicle* v, const World* w);
void Vehicle_edges_wrapAround(Vehicle* v, const World* w);
void Vehicle_edges(Vehicle* v, const World* w);

// Multi-Segment (Complexe Path)
static inline Vector2 Path_GetSegmentNormal(Vector2 p, Vector2 a, Vector2 b) {
	Vector2 ap = Vector2Subtract(p, a);
	Vector2 ab = Vector2Subtract(b, a);
	float   abLenSq = Vector2DotProduct(ab, ab);

	if (abLenSq == 0.0f) return a;

	float t = Vector2DotProduct(ap, ab) / abLenSq;
	t = Clamp(t, 0.0f, 1.0f);

	return Vector2Add(a, Vector2Scale(ab, t));
}

void Vehicle_RespawnRandom(Vehicle* v, const World* w);

// Debug:
void Vehicle_Pursuit_DebugDraw(Vector2 predictedPosRaw, Vector2 targetPos,
							   Color c, const World* w);
void Vehicle_Arrive_DebugDraw(Vector2 target, float slowRadius, Color c,
							  const World* w);
void Vehicle_Wander_DebugDraw(const Vehicle* v, const WanderDebugInfo* debug,
							  Color c, const World* w);
#endif // NOC_VEHICLE_H