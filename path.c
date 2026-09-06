#include "path.h"

Path Path_Create(float x1, float y1, float x2, float y2) {
	Path p;
	p.start = (Vector2){x1, y1};
	p.end = (Vector2){x2, y2};
	p.raduis = 10.0f;
	return p;
}

ComplexPath* ComplexPath_Create() {
	ComplexPath* cp = malloc(sizeof(ComplexPath));
	if (!cp) return NULL;
	cp->points = malloc(sizeof(Vector2) * MAX_POINTS);
	if (!cp->points) {
		free(cp);
		return NULL;
	}
	cp->count = 0;
	cp->raduis = 20.0f;
	return cp;
}

void ComplexPath_Destroy(ComplexPath* cp) {
	free(cp->points);
	free(cp);
}

void add_point_to_cp(ComplexPath* cp, float x, float y) {
	if (!cp || cp->count >= MAX_POINTS) return;
	cp->points[cp->count++] = (Vector2){x, y};
}

void ComplexPath_Draw(const ComplexPath* cp) {
	if (!cp || !cp->points) return;

	for (int i = 0; i < cp->count; i++) {
		DrawLineEx(cp->points[i], cp->points[(i + 1) % cp->count], 4.0f,
				   ColorFromHexStr("#04105aff", -1));
		DrawLineEx(cp->points[i], cp->points[(i + 1) % cp->count],
				   cp->raduis * 2, ColorFromHexStr("#5d69bab9", -1));
	}
}

void Path_Draw(const Path* p) {
	DrawLineEx(p->start, p->end, 4.0f, ColorFromHexStr("#04105aff", -1));
	DrawLineEx(p->start, p->end, p->raduis * 2.0f,
			   ColorFromHexStr("#5d69bab9", -1));
}