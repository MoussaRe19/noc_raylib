#include <raylib.h>
#include "memory_arena.h"
#include "shape.h"

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "ShapeBuilder Curved Paths Demo");
    SetTargetFPS(60);

    // Scratch memory arena reset every frame
    Arena frameArena = arena_create_named(KB(128), "Frame Scratch Arena");

    while (!WindowShouldClose()) {
        arena_reset(&frameArena);

        BeginDrawing();
            ClearBackground((Color){ 20, 20, 25, 255 });

            // =================================================================
            // DEMO 1: Explicit Bézier Curves (Quadratic & Cubic)
            // Combines Shape_QuadBezierVertex (fixed lerp) and Shape_BezierVertex
            // =================================================================
            ShapeBuilder heart;
            Shape_Begin(&heart, &frameArena, 32);
            Shape_Vertex(&heart, 200, 230); // Bottom tip

            // Left lobe: Cubic Bézier (2 control points)
            Shape_BezierVertex(&heart, 
                (Vector2){ 100, 150 }, 
                (Vector2){ 130, 80 },  
                (Vector2){ 200, 130 }, 16);

            // Right lobe: Quadratic Bézier (1 control point, fixed implementation)
            Shape_QuadBezierVertex(&heart, 
                (Vector2){ 270, 80 },  
                (Vector2){ 200, 230 }, 16);

            Shape_EndStrip(&heart, SHAPE_CLOSE, RED);

            DrawText("1. Quadratic & Cubic Bézier", 65, 40, 14, RAYWHITE);
            DrawText("Left: Cubic | Right: Quad", 85, 250, 12, GRAY);


            // =================================================================
            // DEMO 2: Catmull-Rom Spline Smoothing (Shape_EndStripSmooth)
            // Reinterprets raw polygon vertices into an organic smooth loop
            // =================================================================
            ShapeBuilder organicBlob;
            Shape_Begin(&organicBlob, &frameArena, 6);
            Shape_Vertex(&organicBlob, 550, 80);
            Shape_Vertex(&organicBlob, 680, 110);
            Shape_Vertex(&organicBlob, 710, 200);
            Shape_Vertex(&organicBlob, 620, 240);
            Shape_Vertex(&organicBlob, 510, 210);
            Shape_Vertex(&organicBlob, 480, 130);

            // Reinterprets pushed points through GetSplinePointCatmullRom
            Shape_EndStripSmooth(&organicBlob, SHAPE_CLOSE, 12, LIME);

            DrawText("2. Catmull-Rom Smoothing", 500, 40, 14, RAYWHITE);
            DrawText("6 sharp points -> Organic spline", 500, 250, 12, GRAY);


            // =================================================================
            // DEMO 3: True Circular Corner Filleting (Shape_EndStripRounded)
            // Turns sharp polygon/box corners into exact circular arcs
            // =================================================================
            ShapeBuilder roundedBadge;
            Shape_Begin(&roundedBadge, &frameArena, 6);
            Shape_Vertex(&roundedBadge, 70, 360);
            Shape_Vertex(&roundedBadge, 270, 360);
            Shape_Vertex(&roundedBadge, 330, 420);
            Shape_Vertex(&roundedBadge, 270, 480);
            Shape_Vertex(&roundedBadge, 70, 480);
            Shape_Vertex(&roundedBadge, 110, 420);

            // Fillets every sharp corner with a 14.0px radius arc
            Shape_EndStripRounded(&roundedBadge, SHAPE_CLOSE, 14.0f, 8, SKYBLUE);

            DrawText("3. Circular Corner Filleting", 70, 320, 14, RAYWHITE);
            DrawText("Rounded UI Badge (R=14px)", 80, 510, 12, GRAY);


            // =================================================================
            // DEMO 4: LIFO Nested Curved Shapes
            // Both outer rounded frame and inner smoothed diamond share frameArena
            // =================================================================
            // [Outer] Sharp rectangle fillet-rounded
            ShapeBuilder outerBox;
            Shape_Begin(&outerBox, &frameArena, 4);
            Shape_Vertex(&outerBox, 480, 350);
            Shape_Vertex(&outerBox, 720, 350);
            Shape_Vertex(&outerBox, 720, 490);
            Shape_Vertex(&outerBox, 480, 490);

            // [Inner] Diamond smoothed into a fluid gem
            ShapeBuilder innerGem;
            Shape_Begin(&innerGem, &frameArena, 4);
            Shape_Vertex(&innerGem, 600, 370);
            Shape_Vertex(&innerGem, 670, 420);
            Shape_Vertex(&innerGem, 600, 470);
            Shape_Vertex(&innerGem, 530, 420);

            // LIFO Order: Inner ends first, then outer
            Shape_EndStripSmooth(&innerGem, SHAPE_CLOSE, 10, GOLD);
            Shape_EndStripRounded(&outerBox, SHAPE_CLOSE, 18.0f, 8, ORANGE);

            DrawText("4. LIFO Nested Curved Shapes", 490, 320, 14, RAYWHITE);
            DrawText("Inner smooth gem inside outer rounded box", 475, 510, 12, GRAY);

            // Frame grid divider lines
            DrawLine(400, 30, 400, 540, (Color){ 40, 40, 50, 255 });
            DrawLine(30, 290, 770, 290, (Color){ 40, 40, 50, 255 });

        EndDrawing();
    }

    CloseWindow();
    return 0;
}