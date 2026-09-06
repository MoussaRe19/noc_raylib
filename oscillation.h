#include "common.h"

typedef struct {
	float amplitude;
	float period;
	float phase;
} SignalWave;

SignalWave SignalWave_create(float amp, float period, float phase);
float      SignalWave_evaluate(SignalWave w, float x);

void SignalWave_update(SignalWave* w);