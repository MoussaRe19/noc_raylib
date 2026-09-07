#include "../vehicle.h"
#include "../vec2.h"
#include "../world.h"

int main(void) {

	srand(time(NULL));

	const int screenWidth = 900;
	const int screenHeight = 900;

	InitWindow(screenWidth, screenHeight, "Steering Behaviour - Wander");
	SetTargetFPS(60);

	World world = World_Create((float)screenWidth, (float)screenHeight, true);

	Vehicle pursuerV = Vehicle_Create(100.0f, 100.0f);
	Vehicle targetV = Vehicle_Create(200.0f, 100.0f);

	WanderDebugInfo debug1, debug2;
	int             caughtCount = 0;

	while (!WindowShouldClose()) {

		WanderConfig cfg1 = WANDER_POLAR_DEFAULT;
		// cfg1.radius = 80.0f;
		// WanderConfig cfg1 = { .distance = 150.0f, .radius = 40.0f, .displace
		// = 0.5f };
		Vector2 wanderP =
			Vehicle_wanderPolar(&pursuerV, &cfg1, &debug1, &world);
		Vehicle_applyForce(&pursuerV, wanderP);

		// WanderDisplacementConfig cfg2 = WANDER_DISPLACEMENT_DEFAULT;
		// cfg2.radius = 80.0f;
		Vector2 wanderD =
			Vehicle_wanderDisplacement(&targetV, NULL, &debug2, &world);
		Vehicle_applyForce(&targetV, wanderD);

		Vehicle_Update(&pursuerV);
		Vehicle_Update(&targetV);

		Vehicle_edges(&pursuerV, &world);
		Vehicle_edges(&targetV, &world);

		float catchDist = pursuerV.r + targetV.r;
		if (World_WrappedDistance(&world, pursuerV.pos, targetV.pos) <
			catchDist) {
			Vehicle_RespawnRandom(&targetV, &world);
			caughtCount++;
		}

		BeginDrawing();
		{
			ClearBackground((Color){51, 51, 51, 255});

			Vehicle_Draw(&pursuerV, (Color){255, 255, 255, 150});
			Vehicle_Draw(&targetV, RED);

			Vehicle_Wander_DebugDraw(&pursuerV, &debug1,
									 (Color){255, 255, 255, 150}, &world);
			Vehicle_Wander_DebugDraw(&targetV, &debug2, RED, &world);

			// Clear the FPS oerlay area
			DrawRectangle(0, 0, 220, 60, (Color){51, 51, 51, 255});
			DrawFPS(10, 10);
			DrawText(TextFormat("Caught: %d", caughtCount), 10, 30, 16,
					 RAYWHITE);
		}
		EndDrawing();
	}

	CloseWindow();

	return 0;
}