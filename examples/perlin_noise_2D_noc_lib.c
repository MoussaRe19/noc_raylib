#include <raylib.h>
#include <stdlib.h>
#include <time.h>

#include "perlin_noise_p5.h"

int main(void) {
	srand((unsigned int)time(NULL));

	const int screenWidth = 400;
	const int screenHeight = 400;

	InitWindow(screenWidth, screenHeight, "Strictly 2D Perlin Noise");
	SetTargetFPS(60);

	// Initialize NoiseDetail using the convenience helper with a random seed
	NoiseDetail noiseCfg = Noise_p5_SeededDefault(rand());

	float inc = 0.01f;

	Image     img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color*    pixels = (Color*)img.data;
	Texture2D texture = LoadTextureFromImage(img);

	bool needsUpdate = true;

	while (!WindowShouldClose()) {
		// Press SPACE to pick a new seed (generate a new 2D pattern)
		if (IsKeyPressed(KEY_SPACE)) {
			noiseCfg.seed = rand();
			needsUpdate = true;
		}
		// Press UP/DOWN to adjust octave detail level
		if (IsKeyPressed(KEY_UP) && noiseCfg.octaves < 8) {
			noiseCfg.octaves++;
			needsUpdate = true;
		}
		if (IsKeyPressed(KEY_DOWN) && noiseCfg.octaves > 1) {
			noiseCfg.octaves--;
			needsUpdate = true;
		}

		// Only compute the 2D pixel grid when parameters change
		if (needsUpdate) {
			float yoff = 0.0f;
			for (int y = 0; y < screenHeight; y++) {
				float xoff = 0.0f;
				for (int x = 0; x < screenWidth; x++) {
					int index = y * screenWidth + x;

					// Strictly 2D noise sampling: returns normalized [0.0, 1.0]
					float normVal = Noise_p5_2D(xoff, yoff, &noiseCfg);

					unsigned char brightness =
						(unsigned char)(normVal * 255.0f);
					pixels[index] =
						(Color){brightness, brightness, brightness, 255};

					xoff += inc;
				}
				yoff += inc;
			}

			UpdateTexture(texture, img.data);
			needsUpdate = false;
		}

		BeginDrawing();
		{
			ClearBackground((Color){51, 51, 51, 255});

			DrawTexture(texture, 0, 0, WHITE);

			// HUD Overlay
			DrawRectangle(0, 0, screenWidth, 32, (Color){0, 0, 0, 200});
			DrawText(TextFormat("Octaves: %d (UP/DN)", noiseCfg.octaves), 5, 3,
					 10, RAYWHITE);
			DrawText(TextFormat("Seed: %d (SPACE)", noiseCfg.seed), 5, 16, 10,
					 GREEN);
		}
		EndDrawing();
	}

	UnloadImage(img);
	UnloadTexture(texture);
	CloseWindow();

	return 0;
}