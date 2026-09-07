#define FNL_IMPL
#include "noise.h"

NoiseField Noise_Create(const NoiseConfig* config) {
	NoiseConfig cfg = config ? *config : NOISE_CONFIG_DEFAULT;

	fnl_state s = fnlCreateState();
	s.seed = cfg.seed;
	s.noise_type = cfg.type;
	s.fractal_type = cfg.fractal;
	s.octaves = cfg.octaves;
	s.gain = cfg.gain;
	s.lacunarity = cfg.lacunarity;
	s.frequency = cfg.frequency;
	return s;
}

NoiseField Noise_CreateSeeded(int seed) {
	NoiseConfig cfg = NOISE_CONFIG_DEFAULT;
	cfg.seed = seed;
	return Noise_Create(&cfg);
}

float Noise_Sample3D(const NoiseField* n, float x, float y, float z) {
	return fnlGetNoise3D(n, (FNLfloat)x, (FNLfloat)y, (FNLfloat)z);
}

float Noise_Sample2D(const NoiseField* n, float x, float y) {
	return fnlGetNoise2D(n, (FNLfloat)x, (FNLfloat)y);
}

float Noise_Sample1D(const NoiseField* n, float x) {
	return Noise_Sample2D(n, x, 0.0f);
}

static float Normalize01(float raw) {
	float val = (raw + 1.0f) * 0.5f;
	if (val < 0.0f) return 0.0f;
	if (val > 1.0f) return 1.0f;
	return val;
}

float Noise_Sample3D_01(const NoiseField* n, float x, float y, float z) {
	return Normalize01(Noise_Sample3D(n, x, y, z));
}

float Noise_Sample2D_01(const NoiseField* n, float x, float y) {
	return Normalize01(Noise_Sample2D(n, x, y));
}

float Noise_Sample1D_01(const NoiseField* n, float x) {
	return Normalize01(Noise_Sample1D(n, x));
}

Vector2 Noise_FlowVectorAt(const NoiseField* n, Vector2 pos, float noiseScale) {
	float raw = Noise_Sample2D(n, pos.x * noiseScale, pos.y * noiseScale);
	float angle = raw * PI * 2.0f; // [-1,1] -> full rotation
	return (Vector2){cosf(angle), sinf(angle)};
}

Vector2 Noise_FlowVectorAtTime(const NoiseField* n, Vector2 pos,
							   float noiseScale, float t) {
	float raw = Noise_Sample3D(n, pos.x * noiseScale, pos.y * noiseScale, t);
	float angle = raw * PI * 2.0f;
	return (Vector2){cosf(angle), sinf(angle)};
}

Vector2 Noise_DomainWarp2D(const NoiseField* n, Vector2 pos) {
	FNLfloat x = pos.x, y = pos.y;
	fnlDomainWarp2D(n, &x, &y);
	return (Vector2){(float)x, (float)y};
}

void Noise_FillPixelsGrayscale(const NoiseField* n, Color* pixels, int width,
							   int height, float xOff, float yOff,
							   float noiseScale) {
	float yo = yOff;
	for (int y = 0; y < height; y++) {
		float xo = xOff;
		for (int x = 0; x < width; x++) {
			float         v = Noise_Sample2D_01(n, xo, yo);
			unsigned char c = (unsigned char)(v * 255.0f);
			pixels[y * width + x] = (Color){c, c, c, 255};
			xo += noiseScale;
		}
		yo += noiseScale;
	}
}

void Noise_FillPixelsGrayscaleTime(const NoiseField* n, Color* pixels,
								   int width, int height, float xOff,
								   float yOff, float zOff, float noiseScale) {
	float yo = yOff;
	for (int y = 0; y < height; y++) {
		float xo = xOff;
		for (int x = 0; x < width; x++) {
			float         v = Noise_Sample3D_01(n, xo, yo, zOff);
			unsigned char c = (unsigned char)(v * 255.0f);
			pixels[y * width + x] = (Color){c, c, c, 255};
			xo += noiseScale;
		}
		yo += noiseScale;
	}
}