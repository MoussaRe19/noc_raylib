#include <raylib.h>
#include <stdlib.h>
#include <time.h>

// Define implementation in one C file before including noise.h
#include "noise.h"

int main(void) {
	srand((unsigned int)time(NULL));

	const int screenWidth = 400;
	const int screenHeight = 400;

	InitWindow(screenWidth, screenHeight, "2D Noise Generator (FastNoiseLite)");
	SetTargetFPS(60);

	// Initialize noise configuration with a random seed
	NoiseConfig config = NOISE_CONFIG_DEFAULT;
	config.seed = rand();
	NoiseField noiseField = Noise_Create(&config);

	float inc = 0.01f; // Noise scale step per pixel

	Image     img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color*    pixels = (Color*)img.data;
	Texture2D texture = LoadTextureFromImage(img);

	bool needsUpdate = true;

	while (!WindowShouldClose()) {
		// Press SPACE to pick a new seed
		if (IsKeyPressed(KEY_SPACE)) {
			config.seed = rand();
			noiseField = Noise_Create(&config);
			needsUpdate = true;
		}

		// Press UP/DOWN to adjust octave detail level
		if (IsKeyPressed(KEY_UP) && config.octaves < 8) {
			config.octaves++;
			noiseField = Noise_Create(&config);
			needsUpdate = true;
		}
		if (IsKeyPressed(KEY_DOWN) && config.octaves > 1) {
			config.octaves--;
			noiseField = Noise_Create(&config);
			needsUpdate = true;
		}

		// Only re-fill pixel buffer and update texture when parameters change
		if (needsUpdate) {
			Noise_FillPixelsGrayscale(&noiseField, pixels, screenWidth,
									  screenHeight, 0.0f, 0.0f, inc);
			UpdateTexture(texture, img.data);
			needsUpdate = false;
		}

		BeginDrawing();
		{
			ClearBackground((Color){51, 51, 51, 255});

			DrawTexture(texture, 0, 0, WHITE);

			// HUD Overlay
			DrawRectangle(0, 0, screenWidth, 32, (Color){0, 0, 0, 200});
			DrawText(TextFormat("Octaves: %d (UP/DN)", config.octaves), 5, 3,
					 10, RAYWHITE);
			DrawText(TextFormat("Seed: %d (SPACE)", config.seed), 5, 16, 10,
					 GREEN);
		}
		EndDrawing();
	}

	UnloadImage(img);
	UnloadTexture(texture);
	CloseWindow();

	return 0;
}