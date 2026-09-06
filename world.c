#include "world.h"

World World_Create(float width, float height, bool isWrapped) {
	World w;
	w.width = width;
	w.height = height;
	w.isWrapped = isWrapped;
	return w;
}

Vector2 World_WrappedDelta(const World* w, Vector2 from, Vector2 to) {
	Vector2 d = Vector2Subtract(to, from);

	if (!w->isWrapped) return d;

	if (d.x > w->width / 2.0f)
		d.x -= w->width;
	else if (d.x < -w->width / 2.0f)
		d.x += w->width;

	if (d.y > w->height / 2.0f)
		d.y -= w->height;
	else if (d.y < -w->height / 2.0f)
		d.y += w->height;

	return d;
}

float World_WrappedDistance(const World* w, Vector2 from, Vector2 to) {
	return Vector2Length(World_WrappedDelta(w, from, to));
}

Vector2 World_WrapPositionForDisplay(const World* w, Vector2 p) {
	while (p.x < 0)
		p.x += w->width;
	while (p.x >= w->width)
		p.x -= w->width;
	while (p.y < 0)
		p.y += w->height;
	while (p.y >= w->height)
		p.y -= w->height;
	return p;
}