#include "shape.h"
#include <raymath.h>
#include <raylib.h>
#include <math.h>

void Shape_Begin(ShapeBuilder* sb, Arena* frame_arena, size_t reserveHint) {
    sb->arena = frame_arena;
    sb->temp  = arena_temp_begin(frame_arena);
    sb->points.data = NULL;
    sb->points.count = 0;
    sb->points.capacity = 0;
    if (reserveHint > 0) {
        ma_da_reserve(frame_arena, &sb->points, reserveHint);
    }
}

void Shape_Vertex(ShapeBuilder* sb, float x, float y) {
    ma_da_push(sb->arena, &sb->points, ((Vector2){x, y}));
}

void Shape_VertexV(ShapeBuilder* sb, Vector2 pos) {
    ma_da_push(sb->arena, &sb->points, pos);
}

void Shape_EndStrip(ShapeBuilder* sb, ShapeMode mode, Color color) {
    if (sb->points.count >= 2) {
        if (mode == SHAPE_CLOSE) {
            ma_da_push(sb->arena, &sb->points, sb->points.data[0]);
        }
        DrawLineStrip(sb->points.data, (int)sb->points.count, color);
    }
    arena_temp_end(sb->temp);
}

void Shape_EndPath(ShapeBuilder* sb, ShapeMode mode, float radius,
                   Color coreColor, Color outerColor) {
    if (sb->points.count >= 2) {
        size_t loops = (mode == SHAPE_CLOSE) ? sb->points.count : sb->points.count - 1;
        for (size_t i = 0; i < loops; i++) {
            Vector2 p1 = sb->points.data[i];
            Vector2 p2 = sb->points.data[(i + 1) % sb->points.count];
            DrawLineEx(p1, p2, radius * 2.0f, outerColor);
            DrawLineEx(p1, p2, 4.0f, coreColor);
        }
    }
    arena_temp_end(sb->temp);
}

ComplexPath* Shape_EndToComplexPath(ShapeBuilder* sb, Arena* persistentArena, float radius) {
    if (sb->points.count == 0) {
        arena_temp_end(sb->temp);
        return NULL;
    }

    ComplexPath* cp = MA_PushStruct(persistentArena, ComplexPath);
    cp->count  = (int)sb->points.count;
    cp->raduis = radius;
    cp->points = MA_PushArrayCopy(persistentArena, Vector2, sb->points.data, sb->points.count);
    arena_temp_end(sb->temp);
    return cp;
}



// =======================================************************$$$$$$$$$$$$****



// ---------------------------------------------------------------------------
// Explicit Bezier vertex commands (SVG / pen-tool style)
// ---------------------------------------------------------------------------

// Add this static helper near the top of shape.c (raylib has no quad evaluator, so we write it)
static inline Vector2 QuadBezierPoint(Vector2 p0, Vector2 c, Vector2 p1, float t) {
    Vector2 a = Vector2Lerp(p0, c, t);
    Vector2 b = Vector2Lerp(c, p1, t);
    return Vector2Lerp(a, b, t);
}

void Shape_QuadBezierVertex(ShapeBuilder* sb, Vector2 cp, Vector2 end, int segments) {
    if (sb->points.count == 0 || segments < 1) return;
    Vector2 p0 = sb->points.data[sb->points.count - 1];
    for (int i = 1; i <= segments; i++) {
        float t = (float)i / (float)segments;
        ma_da_push(sb->arena, &sb->points, QuadBezierPoint(p0, cp, end, t));
    }
}

void Shape_BezierVertex(ShapeBuilder* sb, Vector2 cp1, Vector2 cp2, Vector2 end, int segments) {
    if (sb->points.count == 0 || segments < 1) return;
    Vector2 p0 = sb->points.data[sb->points.count - 1];
    for (int i = 1; i <= segments; i++) {
        float t = (float)i / (float)segments;
        ma_da_push(sb->arena, &sb->points, GetSplinePointBezierCubic(p0, cp1, cp2, end, t));
    }
}

// ---------------------------------------------------------------------------
// Catmull-Rom smoothing over the points you already pushed via Shape_Vertex
// ---------------------------------------------------------------------------

void Shape_EndStripSmooth(ShapeBuilder* sb, ShapeMode mode, int segmentsPerSpan, Color color) {
    size_t n = sb->points.count;
    if (n < 3 || segmentsPerSpan < 1) {
        if (n >= 2) DrawLineStrip(sb->points.data, (int)n, color);
        arena_temp_end(sb->temp);
        return;
    }

    // Catmull-Rom needs a point before the first and after the last.
    // Closed: wrap around. Open: mirror the end segments (a phantom point).
    MA_DynArray(Vector2) ctrl = {0};
    if (mode == SHAPE_CLOSE) {
        ma_da_push(sb->arena, &ctrl, sb->points.data[n - 1]);
        for (size_t i = 0; i < n; i++) ma_da_push(sb->arena, &ctrl, sb->points.data[i]);
        ma_da_push(sb->arena, &ctrl, sb->points.data[0]);
        ma_da_push(sb->arena, &ctrl, sb->points.data[1 % n]);
    } else {
        Vector2 phantomStart = Vector2Subtract(sb->points.data[0],
                                   Vector2Subtract(sb->points.data[1], sb->points.data[0]));
        Vector2 phantomEnd   = Vector2Add(sb->points.data[n - 1],
                                   Vector2Subtract(sb->points.data[n - 1], sb->points.data[n - 2]));
        ma_da_push(sb->arena, &ctrl, phantomStart);
        for (size_t i = 0; i < n; i++) ma_da_push(sb->arena, &ctrl, sb->points.data[i]);
        ma_da_push(sb->arena, &ctrl, phantomEnd);
    }

    MA_DynArray(Vector2) smooth = {0};
    size_t spans = ctrl.count - 3;
    ma_da_reserve(sb->arena, &smooth, spans * segmentsPerSpan + 1);
    ma_da_push(sb->arena, &smooth, ctrl.data[1]); // first real through-point

    for (size_t i = 0; i < spans; i++) {
        Vector2 p0 = ctrl.data[i], p1 = ctrl.data[i + 1];
        Vector2 p2 = ctrl.data[i + 2], p3 = ctrl.data[i + 3];
        for (int j = 1; j <= segmentsPerSpan; j++) {
            float t = (float)j / (float)segmentsPerSpan;
            ma_da_push(sb->arena, &smooth, GetSplinePointCatmullRom(p0, p1, p2, p3, t));
        }
    }

    DrawLineStrip(smooth.data, (int)smooth.count, color);
    arena_temp_end(sb->temp); // frees sb->points + ctrl + smooth in one shot
}

// ---------------------------------------------------------------------------
// True circular-arc corner filleting (rounded rectangles, chamfered panels)
// ---------------------------------------------------------------------------

void Shape_EndStripRounded(ShapeBuilder* sb, ShapeMode mode, float radius,
                            int segmentsPerCorner, Color color) {
    size_t n = sb->points.count;
    if (n < 3 || radius <= 0.0f || segmentsPerCorner < 1) {
        if (n >= 2) {
            if (mode == SHAPE_CLOSE) ma_da_push(sb->arena, &sb->points, sb->points.data[0]);
            DrawLineStrip(sb->points.data, (int)sb->points.count, color);
        }
        arena_temp_end(sb->temp);
        return;
    }

    MA_DynArray(Vector2) out = {0};
    size_t cornerCount = (mode == SHAPE_CLOSE) ? n : n - 2;
    size_t startIdx    = (mode == SHAPE_CLOSE) ? 0 : 1;

    if (mode != SHAPE_CLOSE) ma_da_push(sb->arena, &out, sb->points.data[0]);

    for (size_t k = 0; k < cornerCount; k++) {
        size_t i = startIdx + k;
        Vector2 A = sb->points.data[(i - 1 + n) % n];
        Vector2 C = sb->points.data[i % n];
        Vector2 B = sb->points.data[(i + 1) % n];

        Vector2 dirA = Vector2Normalize(Vector2Subtract(A, C));
        Vector2 dirB = Vector2Normalize(Vector2Subtract(B, C));
        float lenA = Vector2Distance(A, C);
        float lenB = Vector2Distance(B, C);

        float dot   = Clamp(Vector2DotProduct(dirA, dirB), -1.0f, 1.0f);
        float theta = acosf(dot);   // interior angle at the corner
        float half  = theta * 0.5f;

        // Nearly a straight line -> nothing to round, keep it as-is.
        if (theta > (PI - 0.01f)) {
            ma_da_push(sb->arena, &out, C);
            continue;
        }

        // Tangent-point distance from the corner along each edge: r / tan(half-angle).
        float t = radius / tanf(half);
        float maxT = fminf(lenA, lenB) * 0.5f;   // don't eat more than half a neighbor edge
        if (t > maxT) t = maxT;
        float rEff = t * tanf(half);             // radius consistent with the clamped tangent length

        if (t < 0.001f || rEff < 0.001f) {
            ma_da_push(sb->arena, &out, C);
            continue;
        }

        Vector2 tangentA = Vector2Add(C, Vector2Scale(dirA, t));
        Vector2 tangentB = Vector2Add(C, Vector2Scale(dirB, t));
        Vector2 bisector = Vector2Normalize(Vector2Add(dirA, dirB));
        float centerDist = rEff / sinf(half);
        Vector2 center   = Vector2Add(C, Vector2Scale(bisector, centerDist));

        float a0 = atan2f(tangentA.y - center.y, tangentA.x - center.x);
        float a1 = atan2f(tangentB.y - center.y, tangentB.x - center.x);
        float delta = a1 - a0;
        while (delta > PI)  delta -= 2.0f * PI;
        while (delta < -PI) delta += 2.0f * PI;

        for (int j = 0; j <= segmentsPerCorner; j++) {
            float tt = (float)j / (float)segmentsPerCorner;
            float a  = a0 + delta * tt;
            Vector2 p = { center.x + rEff * cosf(a), center.y + rEff * sinf(a) };
            ma_da_push(sb->arena, &out, p);
        }
    }

    if (mode != SHAPE_CLOSE) ma_da_push(sb->arena, &out, sb->points.data[n - 1]);
    else                     ma_da_push(sb->arena, &out, out.data[0]);

    DrawLineStrip(out.data, (int)out.count, color);
    arena_temp_end(sb->temp); // frees sb->points + out
}