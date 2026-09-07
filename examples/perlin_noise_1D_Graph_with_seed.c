#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>
#include <stdlib.h>
#include <time.h>

#include "third_party/stb/stb_perlin.h"

int main(void) {
	srand(time(NULL));
	int seed = rand();

	const int screenWidth = 900;
	const int screenHeight = 900;

	InitWindow(screenWidth, screenHeight, "1D Noise Graph");
	SetTargetFPS(60);

	float inc = 0.01f;
	float start = 0.0f;

	Vector2 points[screenWidth];

	while (!WindowShouldClose()) {
		float xoff = start;
		for (int x = 0; x < screenWidth; x++) {
			float noiseVal =
				stb_perlin_noise3_seed(xoff, 0.0f, 0.0f, 0, 0, 0, seed);

			float y = Remap(noiseVal, -1.0f, 1.0f, 0.0f, (float)screenHeight);

			points[x] = (Vector2){(float)x, y};
			xoff += inc;
		}

		start += inc;

		BeginDrawing();
		{
			ClearBackground((Color){51, 51, 51, 255});

			DrawLineStrip(points, screenWidth, WHITE);

			// Clear the FPS overlay area
			DrawRectangle(0, 0, 80, 20, (Color){51, 51, 51, 255});

			DrawFPS(0, 0);
		}
		EndDrawing();
	}

	CloseWindow();

	return 0;
}