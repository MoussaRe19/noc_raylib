#ifndef NOC_NOISE_P5_H
#define NOC_NOISE_P5_H

#include "third_party/stb/stb_perlin.h"

/* Mirrors p5.js's noiseDetail(lod, falloff) plus an explicit seed, since
 * stb_perlin's fbm function has no built-in seed support — we implement
 * fbm ourselves by summing octaves of stb_perlin_noise3_seed(), which is
 * the only stb_perlin variant that actually takes a seed. */
typedef struct {
	int   octaves;
	float falloff;    // gain per octave
	float lacunarity; // frequency multiplier per octave
	int   seed;
} NoiseDetail;

/* p5.js defaults: 4 octaves, 0.5 falloff, lacunarity 2.0.
 * seed = 0 reproduces p5's un-reseeded default noise field. */
#define NOISE_DETAIL_DEFAULT \
	((NoiseDetail){          \
		.octaves = 4, .falloff = 0.5f, .lacunarity = 2.0f, .seed = 0})

/* config: pass NULL to use NOISE_DETAIL_DEFAULT. */
float Noise_p5_1D(float x, const NoiseDetail* config);
float Noise_p5_2D(float x, float y, const NoiseDetail* config);
float Noise_p5_3D(float x, float y, float z, const NoiseDetail* config);

/* Convenience: build a NoiseDetail with default shape but a specific seed,
 * e.g. Noise_p5_SeededDefault(rand()) for a fresh noise field per run. */
NoiseDetail Noise_p5_SeededDefault(int seed);

#endif // NOC_NOISE_P5_H