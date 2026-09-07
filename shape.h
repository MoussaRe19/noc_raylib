#ifndef NOC_SHAPE_H
#define NOC_SHAPE_H

#include "common.h"
#include "memory_arena.h"
#include "path.h"

typedef enum { SHAPE_OPEN, SHAPE_CLOSE } ShapeMode;

typedef struct {
	Arena*    arena;
	ArenaTemp temp;
	MA_DynArray(Vector2) points;
} ShapeBuilder;

// vertices to expect pass 0 if unknown.
void Shape_Begin(ShapeBuilder* sb, Arena* frame_arena, size_t reserveHint);

void Shape_Vertex(ShapeBuilder* sb, float x, float y);
void Shape_VertexV(ShapeBuilder* sb, Vector2 pos);

void Shape_EndStrip(ShapeBuilder* sb, ShapeMode mode, Color color);

void Shape_EndPath(ShapeBuilder* sb, ShapeMode mode, float radius,
				   Color coreColor, Color outerColor);

ComplexPath* Shape_EndToComplexPath(ShapeBuilder* sb, Arena* persistentArena,
									float radius);

// =======================================************************$$$$$$$$$$$$****

// Explicit curve commands — operate on the last pushed vertex as the curve's
// start point.
void Shape_QuadBezierVertex(ShapeBuilder* sb, Vector2 cp, Vector2 end,
							int segments);
void Shape_BezierVertex(ShapeBuilder* sb, Vector2 cp1, Vector2 cp2, Vector2 end,
						int segments);

// Reinterpret the already-pushed points as through-points of a Catmull-Rom
// spline.
void Shape_EndStripSmooth(ShapeBuilder* sb, ShapeMode mode, int segmentsPerSpan,
						  Color color);

// Reinterpret the already-pushed points as sharp corners and fillet each with
// radius r.
void Shape_EndStripRounded(ShapeBuilder* sb, ShapeMode mode, float radius,
						   int segmentsPerCorner, Color color);

#endif