#include "common.h"
#include "memory_arena.h"

typedef struct {
	Vector2 pos;
	float   r;
	float   rSquared;
} Circle;

typedef struct {
	Vector2 pos;
	void*   userData;
} Point;

typedef struct QuadTree {
	Rectangle        boundary;
	int              capacity;
	Point*           points;
	int              count;
	bool             divided;
	Arena*           arena; // frame-lifetime, no per-node free needed
	struct QuadTree* northwest;
	struct QuadTree* northeast;
	struct QuadTree* southwest;
	struct QuadTree* southeast;
} QuadTree;

bool Rectangle_contains(Rectangle centeredRec, Point point);

bool      Rectangle_intersects(Rectangle centeredRec, Rectangle centeredRange);
bool      Circle_contains(Circle c, Point point);
bool      Circle_intersects(Rectangle centeredRec, Circle rangeC);
Circle    Circle_Create(float x, float y, float r);
QuadTree* QuadTree_Create(Arena* arena, Rectangle rec, int cap);
void      QuadTree_print(const QuadTree* qtree);

void QuadTree_subdivide(QuadTree* qtree);
bool QuadTree_insert(QuadTree* qtree, Point point);

void QuadTree_query_rect_range(const QuadTree* qtree, Rectangle range,
							   Point** points, int* count, int maxOut);

void QuadTree_query_circle_range(const QuadTree* qtree, Circle range,
								 Point** points, int* count, int maxOut);