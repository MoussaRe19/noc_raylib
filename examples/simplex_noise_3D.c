#include <raylib.h>
#include <stdlib.h>
#include <time.h>

#include "noise.h"

int main(void) {
	srand((unsigned int)time(NULL));

	const int screenWidth = 400;
	const int screenHeight = 400;

	InitWindow(screenWidth, screenHeight, "Animated 3D Noise Generator");
	SetTargetFPS(60);

	// Initialize noise configuration
	NoiseConfig config = NOISE_CONFIG_DEFAULT;
	config.seed = rand();
	NoiseField noiseField = Noise_Create(&config);

	float inc = 0.01f;      // Spatial noise scale per pixel
	float zOff = 0.0f;      // Z-axis time offset for animation
	float zSpeed = 0.5f;    // Animation evolution speed

	Image     img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color*    pixels = (Color*)img.data;
	Texture2D texture = LoadTextureFromImage(img);

	while (!WindowShouldClose()) {
		// Press SPACE to pick a new seed
		if (IsKeyPressed(KEY_SPACE)) {
			config.seed = rand();
			noiseField = Noise_Create(&config);
		}

		// Press UP/DOWN to adjust octave detail level
		if (IsKeyPressed(KEY_UP) && config.octaves < 8) {
			config.octaves++;
			noiseField = Noise_Create(&config);
		}
		if (IsKeyPressed(KEY_DOWN) && config.octaves > 1) {
			config.octaves--;
			noiseField = Noise_Create(&config);
		}

		// Update the Z time dimension using delta time
		zOff += GetFrameTime() * zSpeed;

		// Re-fill the pixel buffer each frame with current zOff depth
		Noise_FillPixelsGrayscaleTime(&noiseField, pixels, screenWidth,
									  screenHeight, 0.0f, 0.0f, zOff, inc);
		UpdateTexture(texture, img.data);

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