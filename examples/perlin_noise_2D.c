#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>
#include <stdlib.h>
#include <time.h>

#include "random.h"
#include "third_party/stb/stb_perlin.h"

// 2D Noise matching p5.js noise(x, y)
float p5_noise2D(float x, float y) {
	// 4 octaves, lacunarity 2.0, gain 0.5 (p5.js defaults)
	float raw = stb_perlin_fbm_noise3(x, y, 0.0f, 2.0f, 0.5f, 4);

	// Remap STB's [-1.0, 1.0] range to p5's [0.0, 1.0] range
	float val = (raw + 1.0f) * 0.5f;

	// Safety clamp
	if (val < 0.0f) return 0.0f;
	if (val > 1.0f) return 1.0f;
	return val;
}

// 1D Noise matching p5.js noise(x)
float p5_noise1D(float x) {
	return p5_noise2D(x, 0.0f);
}

// 3D Noise matching p5.js noise(x, y, z) - great for time-based animation
float p5_noise3D(float x, float y, float z) {
	float raw = stb_perlin_fbm_noise3(x, y, z, 2.0f, 0.5f, 4);
	float val = (raw + 1.0f) * 0.5f;

	if (val < 0.0f) return 0.0f;
	if (val > 1.0f) return 1.0f;
	return val;
}

int main(void) {
	srand(time(NULL));
	int seed = rand();

	const int screenWidth = 200;
	const int screenHeight = 200;

	InitWindow(screenWidth, screenHeight, "2D Perlin Noise");
	SetTargetFPS(60);

	float inc = 0.01f;
	float start = 0.0f;

	Image  img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color* pixels = (Color*)img.data;

	Texture2D texture = LoadTextureFromImage(img);

	while (!WindowShouldClose()) {
		float yoff = start;
		for (int y = 0; y < screenHeight; y++) {
			float xoff = start;
			for (int x = 0; x < screenWidth; x++) {
				int index = y * screenWidth + x;

				// float randVal = RandomFloat(0.0f, 255.0f);
				float noiseVal =
					stb_perlin_noise3_seed(xoff, yoff, 0.0f, 0, 0, 0, seed);

				// float noiseVal =
				// 	stb_perlin_fbm_noise3(xoff, yoff, 0.0f, 2.0f, 0.5f, 4);

				float normNoiseVal = Remap(noiseVal, -1.0f, 1.0f, 0.0f, 1.0f);
				normNoiseVal *= 255.0f;

				// normNoiseVal = p5_noise2D(xoff, yoff) * 255.0f;

				unsigned char r = (unsigned char)normNoiseVal;
				unsigned char g = (unsigned char)normNoiseVal;
				unsigned char b = (unsigned char)normNoiseVal;

				pixels[index] = (Color){r, g, b, 255};

				xoff += inc;
			}
			yoff += inc;
		}

		start += inc;

		UpdateTexture(texture, img.data);

		BeginDrawing();
		{
			ClearBackground((Color){51, 51, 51, 255});

			DrawTexture(texture, 0, 0, WHITE);

			// Clear the FPS overlay area
			DrawRectangle(0, 0, 80, 20, (Color){51, 51, 51, 255});

			DrawFPS(0, 0);
		}
		EndDrawing();
	}

	UnloadImage(img);
	UnloadTexture(texture);
	CloseWindow();

	return 0;
}