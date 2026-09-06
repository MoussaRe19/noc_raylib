#ifndef NOC_COMMON_H
#define NOC_COMMON_H

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#include <string.h>
#include <float.h>

#define TWO_PI PI * 2.0f

// Project core libraries
// #include "memory_arena.h"

static inline Color ColorFromHexStr(const char* hexStr, int alpha) {
	if (!hexStr || hexStr[0] != '#') return WHITE;

	const char* hex = hexStr + 1;
	size_t      len = strlen(hex);

	unsigned int value = 0;

	if (len == 6) {
		if (sscanf(hex, "%06x", &value) != 1) return WHITE;

		unsigned char finalAlpha = (alpha < 0) ? 255 : (unsigned char)alpha;

		return (Color){(unsigned char)((value >> 16) & 0xFF),
					   (unsigned char)((value >> 8) & 0xFF),
					   (unsigned char)(value & 0xFF), finalAlpha};
	}

	if (len == 8) {
		if (sscanf(hex, "%08x", &value) != 1) return WHITE;

		unsigned char finalAlpha =
			(alpha < 0) ? (unsigned char)(value & 0xFF) : (unsigned char)alpha;

		return (Color){(unsigned char)((value >> 24) & 0xFF),
					   (unsigned char)((value >> 16) & 0xFF),
					   (unsigned char)((value >> 8) & 0xFF), finalAlpha};
	}

	return WHITE;
}

#endif // NOC_COMMON_H