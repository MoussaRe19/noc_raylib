#include <raylib.h>

int main(void) {
	const int screenWidth = 600;
	const int screenHeight = 400;

	InitWindow(screenWidth, screenHeight, "Raylib - Pixel Array Manipulation");
	SetTargetFPS(60);

	// Create CPU-side image buffer (RGBA)
	Image  img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color* pixels = (Color*)img.data;

	// Upload initial image to GPU as a texture
	Texture2D texture = LoadTextureFromImage(img);

	while (!WindowShouldClose()) {
		// Fill pixel buffer with a smooth gradient
		for (int y = 0; y < screenHeight; y++) {
			for (int x = 0; x < screenWidth; x++) {
				int index = y * screenWidth + x; // 2D -> 1D mapping

				unsigned char r =
					(unsigned char)(((float)x / screenWidth) * 255.0f);
				unsigned char g =
					(unsigned char)(((float)y / screenHeight) * 255.0f);

				pixels[index] = (Color){r, g, 128, 255};
			}
		}

		// Push updated CPU buffer to GPU texture
		UpdateTexture(texture, img.data);

		BeginDrawing();
		{
			ClearBackground(BLACK);
			DrawTexture(texture, 0, 0, WHITE);
			DrawFPS(10, 10);
		}
		EndDrawing();
	}

	UnloadImage(img);
	UnloadTexture(texture);
	CloseWindow();

	return 0;
}