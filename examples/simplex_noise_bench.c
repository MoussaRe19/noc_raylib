#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "noise.h"

// Precision timer in seconds
static double get_time_sec(void) {
	return (double)clock() / (double)CLOCKS_PER_SEC;
}

// Structure to hold benchmark results
typedef struct {
	const char*    name;
	fnl_noise_type type;
	double         time_2d_ms;
	double         time_3d_ms;
} BenchmarkResult;

int main(void) {
	// Benchmark configuration
	const int   size2D = 2000;              // 2000x2000 = 4,000,000 samples
	const int   size3D = 160;               // 160x160x160 = 4,096,000 samples
	const float step = 0.01f;

	const BenchmarkResult targets[] = {
		{"Value Noise", FNL_NOISE_VALUE, 0, 0},
		{"Perlin Noise", FNL_NOISE_PERLIN, 0, 0},
		{"OpenSimplex2", FNL_NOISE_OPENSIMPLEX2, 0, 0},
		{"OpenSimplex2S", FNL_NOISE_OPENSIMPLEX2S, 0, 0},
		{"Cellular (Worley)", FNL_NOISE_CELLULAR, 0, 0}};
	const int numTargets = sizeof(targets) / sizeof(targets[0]);

	printf("==============================================================\n");
	printf(" FastNoiseLite Benchmark (C99)\n");
	printf(" 2D Samples: %d x %d (%d total)\n", size2D, size2D,
		   size2D * size2D);
	printf(" 3D Samples: %d x %d x %d (%d total)\n", size3D, size3D, size3D,
		   size3D * size3D * size3D);
	printf(
		"==============================================================\n\n");

	// Prevent compiler from optimizing away sampling loops
	volatile float accumulator = 0.0f;

	BenchmarkResult results[numTargets];

	for (int i = 0; i < numTargets; i++) {
		results[i] = targets[i];

		NoiseConfig config = NOISE_CONFIG_DEFAULT;
		config.type = results[i].type;
		config.fractal = FNL_FRACTAL_NONE; // Raw performance without octaves
		NoiseField field = Noise_Create(&config);

		// --- 2D Benchmark ---
		double start2D = get_time_sec();
		for (int y = 0; y < size2D; y++) {
			for (int x = 0; x < size2D; x++) {
				accumulator += Noise_Sample2D(&field, x * step, y * step);
			}
		}
		double end2D = get_time_sec();
		results[i].time_2d_ms = (end2D - start2D) * 1000.0;

		// --- 3D Benchmark ---
		double start3D = get_time_sec();
		for (int z = 0; z < size3D; z++) {
			for (int y = 0; y < size3D; y++) {
				for (int x = 0; x < size3D; x++) {
					accumulator +=
						Noise_Sample3D(&field, x * step, y * step, z * step);
				}
			}
		}
		double end3D = get_time_sec();
		results[i].time_3d_ms = (end3D - start3D) * 1000.0;

		printf("Completed: %s\n", results[i].name);
	}

	// Print summary results table
	printf("\n%-20s | %-15s | %-15s\n", "Algorithm", "2D Time (ms)",
		   "3D Time (ms)");
	printf("---------------------|-----------------|-----------------\n");
	for (int i = 0; i < numTargets; i++) {
		printf("%-20s | %-15.2f | %-15.2f\n", results[i].name,
			   results[i].time_2d_ms, results[i].time_3d_ms);
	}
	printf("---------------------|-----------------|-----------------\n");

	// Dummy print to ensure compiler retains loop execution
	(void)accumulator;

	return 0;
}