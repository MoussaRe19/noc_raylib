// noise_p5.c
#include "perlin_noise_p5.h"

static float NormalizeNoise(float raw) {
	float val = (raw + 1.0f) * 0.5f; // roughly [-1,1] -> [0,1]
	if (val < 0.0f) return 0.0f;
	if (val > 1.0f) return 1.0f;
	return val;
}

float Noise_p5_3D(float x, float y, float z, const NoiseDetail* config) {
	NoiseDetail cfg = config ? *config : NOISE_DETAIL_DEFAULT;

	float amplitude = 1.0f;
	float frequency = 1.0f;
	float sum = 0.0f;
	float maxAmplitude = 0.0f;

	for (int i = 0; i < cfg.octaves; i++) {
		sum += stb_perlin_noise3_seed(x * frequency, y * frequency,
									  z * frequency, 0, 0, 0, cfg.seed) *
			   amplitude;
		maxAmplitude += amplitude;
		amplitude *= cfg.falloff;
		frequency *= cfg.lacunarity;
	}

	float raw = (maxAmplitude > 0.0f) ? (sum / maxAmplitude)
									  : 0.0f; // normalize back to ~[-1,1]
	return NormalizeNoise(raw);
}

float Noise_p5_2D(float x, float y, const NoiseDetail* config) {
	return Noise_p5_3D(x, y, 0.0f, config);
}

float Noise_p5_1D(float x, const NoiseDetail* config) {
	return Noise_p5_3D(x, 0.0f, 0.0f, config);
}

NoiseDetail Noise_p5_SeededDefault(int seed) {
	NoiseDetail cfg = NOISE_DETAIL_DEFAULT;
	cfg.seed = seed;
	return cfg;
}