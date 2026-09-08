#include <raylib.h>
#include <raymath.h>
#include "memory_arena.h"

typedef struct Cell {
	float a;
	float b;
} Cell;

typedef MA_Grid(Cell) CellGrid;

static const float dA = 1.0f;
static const float dB = 0.5f;
static const float feed = 0.055;
static const float k = 0.062;

static const float LAPLACIAN_KERNEL[3][3] = {
	{0.05f, 0.20f, 0.05f}, {0.20f, -1.00f, 0.20f}, {0.05f, 0.20f, 0.05f}};

Cell laplace(int y, int x, int height, int width, CellGrid* current) {
	float sumA = 0.0;
	float sumB = 0.0;

	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			const int ny = Clamp(y + i, 0, height - 1);
			const int nx = Clamp(x + j, 0, width - 1);

			const float weight = LAPLACIAN_KERNEL[i + 1][j + 1];
			sumA += MA_GridAtP(current, ny, nx).a * weight;
			sumB += MA_GridAtP(current, ny, nx).b * weight;
		}
	}

	return (Cell){sumA, sumB};
}

void swap(CellGrid** a, CellGrid** b) {
	CellGrid* temp = *a;
	*a = *b;
	*b = temp;
}

int main(void) {
	const int screenWidth = 200;
	const int screenHeight = 200;
	const int windowScale = 2;

	InitWindow(screenWidth * windowScale, screenHeight * windowScale,
			   "Reaction-Diffusion (Gray-Scott Model)");
	SetTargetFPS(60);

	Arena mem = arena_create(MB(1));

	CellGrid grid_a =
		MA_GridAllocZero(&mem, CellGrid, Cell, screenHeight, screenWidth);
	CellGrid grid_b =
		MA_GridAllocZero(&mem, CellGrid, Cell, screenHeight, screenWidth);

	CellGrid* current = &grid_a;
	CellGrid* next = &grid_b;

	for (int y = 0; y < screenHeight; y++) {
		for (int x = 0; x < screenWidth; x++) {
			MA_GridAtP(current, y, x) = (Cell){.a = 1.0f, .b = 0.0f};
			MA_GridAtP(next, y, x) = (Cell){.a = 1.0f, .b = 0.0f};
		}
	}

	for (int y = 95; y < 105; y++) {
		for (int x = 95; x < 105; x++) {
			MA_GridAtP(current, y, x).b = 1.0f;
		}
	}

	// Create CPU-side image buffer (RGBA)
	Image  img = GenImageColor(screenWidth, screenHeight, BLANK);
	Color* pixels = (Color*)img.data;

	// Upload initial image to GPU as a texture
	Texture2D texture = LoadTextureFromImage(img);

	while (!WindowShouldClose()) {

		for (int y = 0; y < screenHeight; y++) {
			for (int x = 0; x < screenWidth; x++) {
				float a = MA_GridAtP(current, y, x).a;
				float b = MA_GridAtP(current, y, x).b;

				Cell lap = laplace(y, x, screenHeight, screenWidth, current);

				float newA =
					a + (dA * lap.a) - (a * b * b) + (feed * (1.0f - a));
				float newB = b + (dB * lap.b) + (a * b * b) - ((k + feed) * b);

				MA_GridAtP(next, y, x).a = Clamp(newA, 0.0f, 1.0f);
				MA_GridAtP(next, y, x).b = Clamp(newB, 0.0f, 1.0f);
			}
		}

		// Fill pixel buffer with a smooth gradient
		for (int y = 0; y < screenHeight; y++) {
			for (int x = 0; x < screenWidth; x++) {
				float a = MA_GridAtP(next, y, x).a;
				float b = MA_GridAtP(next, y, x).b;

				float val = (float)((a - b) * 255.0f);

				unsigned char c = (unsigned char)(Clamp(val, 0.0f, 255.0f));

				int index = y * screenWidth + x;
				pixels[index] = (Color){c, c, c, 255};
			}
		}

		// Push updated CPU buffer to GPU texture
		UpdateTexture(texture, img.data);

		swap(&current, &next);

		BeginDrawing();
		{
			ClearBackground(BLACK);
			DrawTexturePro(
				texture,
				(Rectangle){0, 0, (float)screenWidth, (float)screenHeight},
				(Rectangle){0, 0, (float)(screenWidth * windowScale),
							(float)(screenHeight * windowScale)},
				(Vector2){0, 0}, 0.0f, WHITE);
			// DrawTexture(texture, 0, 0, WHITE);
			DrawFPS(10, 10);
		}
		EndDrawing();
	}

	UnloadImage(img);
	UnloadTexture(texture);
	CloseWindow();

	arena_destroy(&mem);

	return 0;
}