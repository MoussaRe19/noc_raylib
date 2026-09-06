#include "oscillation.h"

SignalWave SignalWave_create(float amp, float period, float phase) {
	SignalWave w;
	w.amplitude = amp;
	w.period = period;
	w.phase = phase;
	return w;
}

float SignalWave_evaluate(SignalWave w, float x) {
	return sinf(w.phase + 2.0f * PI * x / w.period) * w.amplitude;
}

void SignalWave_update(SignalWave* w) {
	w->phase += 0.05;
	w->phase = fmodf(w->phase, 2.0f * PI);
}