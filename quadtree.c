#include "quadtree.h"

bool Rectangle_contains(Rectangle centeredRec, Point point) {
	Rectangle rec = (Rectangle){centeredRec.x - centeredRec.width / 2.0f,
								centeredRec.y - centeredRec.height / 2.0f,
								centeredRec.width, centeredRec.height};
	return CheckCollisionPointRec(point.pos, rec);
}

bool Rectangle_intersects(Rectangle centeredRec, Rectangle centeredRange) {
	Rectangle rec = (Rectangle){centeredRec.x - centeredRec.width / 2.0f,
								centeredRec.y - centeredRec.height / 2.0f,
								centeredRec.width, centeredRec.height};
	Rectangle range = (Rectangle){centeredRange.x - centeredRange.width / 2.0f,
								  centeredRange.y - centeredRange.height / 2.0f,
								  centeredRange.width, centeredRange.height};
	return CheckCollisionRecs(rec, range);
}

bool Circle_contains(Circle c, Point point) {
	return CheckCollisionPointCircle(point.pos, c.pos, c.r);
}

bool Circle_intersects(Rectangle centeredRec, Circle rangeC) {
	Rectangle rec = (Rectangle){centeredRec.x - centeredRec.width / 2.0f,
								centeredRec.y - centeredRec.height / 2.0f,
								centeredRec.width, centeredRec.height};
	return CheckCollisionCircleRec(rangeC.pos, rangeC.r, rec);
}

Circle Circle_Create(float x, float y, float r) {
	Circle c;
	c.pos.x = x;
	c.pos.y = y;
	c.r = r;
	c.rSquared = r * r;
	return c;
}

QuadTree* QuadTree_Create(Arena* arena, Rectangle rec, int cap) {
	QuadTree* qtree = MA_PushStruct(arena, QuadTree);
	if (!qtree) return NULL;
	qtree->points = MA_PushArray(arena, Point, cap);
	if (!qtree->points) return NULL;
	qtree->count = 0;
	qtree->boundary = rec;
	qtree->capacity = cap;
	qtree->divided = false;
	qtree->arena = arena;
	qtree->northwest = qtree->northeast = qtree->southwest = qtree->southeast =
		NULL;
	return qtree;
}

void QuadTree_print(const QuadTree* qtree) {
	if (!qtree) return;
	printf("\n*******************\n");
	printf("Cap: %d\n", qtree->capacity);
	printf("Count: %d\n", qtree->count);
	printf("Boundary: {x=%f, y=%f, w=%f, h=%f}\n", qtree->boundary.x,
		   qtree->boundary.y, qtree->boundary.width, qtree->boundary.height);
	printf("Divided=%d\n", qtree->divided ? 1 : 0);
	if (qtree->divided) {
		QuadTree_print(qtree->northwest);
		QuadTree_print(qtree->northeast);
		QuadTree_print(qtree->southwest);
		QuadTree_print(qtree->southeast);
	}
	printf("\n*******************\n");
}

void QuadTree_subdivide(QuadTree* qtree) {
	if (!qtree) return;

	float x = qtree->boundary.x;
	float y = qtree->boundary.y;
	float w = qtree->boundary.width / 4.0f;
	float h = qtree->boundary.height / 4.0f;

	qtree->northeast = QuadTree_Create(
		qtree->arena, (Rectangle){x + w, y - h, w * 2.0f, h * 2.0f},
		qtree->capacity);
	qtree->northwest = QuadTree_Create(
		qtree->arena, (Rectangle){x - w, y - h, w * 2.0f, h * 2.0f},
		qtree->capacity);
	qtree->southeast = QuadTree_Create(
		qtree->arena, (Rectangle){x + w, y + h, w * 2.0f, h * 2.0f},
		qtree->capacity);
	qtree->southwest = QuadTree_Create(
		qtree->arena, (Rectangle){x - w, y + h, w * 2.0f, h * 2.0f},
		qtree->capacity);

	qtree->divided = true;
}

bool QuadTree_insert(QuadTree* qtree, Point point) {
	if (!qtree) return false;
	if (!Rectangle_contains(qtree->boundary, point)) {
		return false;
	}

	if (qtree->count < qtree->capacity) {
		qtree->points[qtree->count++] = point;
		return true;
	}

	if (!qtree->divided) {
		QuadTree_subdivide(qtree);
	}

	if (QuadTree_insert(qtree->northeast, point) ||
		QuadTree_insert(qtree->northwest, point) ||
		QuadTree_insert(qtree->southeast, point) ||
		QuadTree_insert(qtree->southwest, point)) {
		return true;
	}

	return false;
}

void QuadTree_query_rect_range(const QuadTree* qtree, Rectangle range,
							   Point** points, int* count, int maxOut) {
	if (!qtree || !points || !*points) return;

	if (!Rectangle_intersects(range, qtree->boundary)) return;

	for (int i = 0; i < qtree->count && *count < maxOut; i++) {
		if (Rectangle_contains(range, qtree->points[i])) {
			(*points)[(*count)++] = qtree->points[i];
		}
	}

	if (qtree->divided) {
		QuadTree_query_rect_range(qtree->northwest, range, points, count,
								  maxOut);
		QuadTree_query_rect_range(qtree->northeast, range, points, count,
								  maxOut);
		QuadTree_query_rect_range(qtree->southwest, range, points, count,
								  maxOut);
		QuadTree_query_rect_range(qtree->southeast, range, points, count,
								  maxOut);
	}
}

void QuadTree_query_circle_range(const QuadTree* qtree, Circle range,
								 Point** points, int* count, int maxOut) {
	if (!qtree || !points || !*points) return;

	if (!Circle_intersects(qtree->boundary, range)) return;

	for (int i = 0; i < qtree->count && *count < maxOut; i++) {
		if (Circle_contains(range, qtree->points[i])) {
			(*points)[(*count)++] = qtree->points[i];
		}
	}

	if (qtree->divided) {
		QuadTree_query_circle_range(qtree->northwest, range, points, count,
									maxOut);
		QuadTree_query_circle_range(qtree->northeast, range, points, count,
									maxOut);
		QuadTree_query_circle_range(qtree->southwest, range, points, count,
									maxOut);
		QuadTree_query_circle_range(qtree->southeast, range, points, count,
									maxOut);
	}
}