#ifndef NOISE_H
#define NOISE_H

#include "third_party/fnl/FastNoiseLite.h"
#include "common.h"
#include "vec2.h"

// Alias for fnl_state (initialize once, sample anywhere)
typedef fnl_state NoiseField;

typedef struct {
	int            seed;
	fnl_noise_type type;       // FNL_NOISE_PERLIN, FNL_NOISE_OPENSIMPLEX2,
								 // FNL_NOISE_CELLULAR, FNL_NOISE_VALUE
	fnl_fractal_type fractal;    // FNL_FRACTAL_NONE, FNL_FRACTAL_FBM,
								 // FNL_FRACTAL_RIDGED, FNL_FRACTAL_PINGPONG
	int   octaves;
	float gain;       // Falloff per octave
	float lacunarity;
	float frequency;  // Sample space scale; leave 1.0f if scaling coordinates
								 // manually
} NoiseConfig;

// Defaults: Perlin + 4-octave FBM (matches p5.js noise behavior).
// Note: Seed is set to 0 by default.
#define NOISE_CONFIG_DEFAULT                   \
	((NoiseConfig){.seed = 0,                  \
				   .type = FNL_NOISE_PERLIN,   \
				   .fractal = FNL_FRACTAL_FBM, \
				   .octaves = 4,               \
				   .gain = 0.5f,               \
				   .lacunarity = 2.0f,         \
				   .frequency = 1.0f})

// Pass NULL for config to use NOISE_CONFIG_DEFAULT
NoiseField Noise_Create(const NoiseConfig* config);

// Creates a default field with an explicit seed
NoiseField Noise_CreateSeeded(int seed);

// Raw noise sampling in [-1.0, 1.0] range
float Noise_Sample1D(const NoiseField* n, float x);
float Noise_Sample2D(const NoiseField* n, float x, float y);
float Noise_Sample3D(const NoiseField* n, float x, float y, float z);

// Normalized noise sampling remapped to [0.0, 1.0] (p5.js behavior)
float Noise_Sample1D_01(const NoiseField* n, float x);
float Noise_Sample2D_01(const NoiseField* n, float x, float y);
float Noise_Sample3D_01(const NoiseField* n, float x, float y, float z);

/* --- Flow Fields --- */

// Returns unit heading vector calculated from sampling field as an angle.
// noiseScale: typical range 0.005f to 0.02f for standard display spaces.
Vector2 Noise_FlowVectorAt(const NoiseField* n, Vector2 pos, float noiseScale);

// 3D variant: increment 't' per frame for temporal drift/evolution
Vector2 Noise_FlowVectorAtTime(const NoiseField* n, Vector2 pos,
							   float noiseScale, float t);

// Applies domain warping to 'pos' using internal field settings
Vector2 Noise_DomainWarp2D(const NoiseField* n, Vector2 pos);

/* --- Pixel Buffers --- */

// Fills pre-allocated pixels buffer (width * height Color array) with grayscale
// values. xOff/yOff: noise space offsets for panning. noiseScale: step size
// (typically 0.01f - 0.05f).
void Noise_FillPixelsGrayscale(const NoiseField* n, Color* pixels, int width,
							   int height, float xOff, float yOff,
							   float noiseScale);

// 3D variant: uses zOff for temporal animation without panning artifacts
void Noise_FillPixelsGrayscaleTime(const NoiseField* n, Color* pixels,
								   int width, int height, float xOff,
								   float yOff, float zOff, float noiseScale);

#endif // NOISE_H