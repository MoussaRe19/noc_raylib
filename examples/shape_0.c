#include <raylib.h>
#include "memory_arena.h"
#include "shape.h"

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "ShapeBuilder & LIFO Nested Respect Example");
    SetTargetFPS(60);

    // 1. Setup Memory Arenas
    Arena frameArena      = arena_create_named(KB(64), "Frame Scratch Arena");
    Arena persistentArena = arena_create_named(MB(1),  "Persistent Arena");

    ComplexPath* savedPath = NULL;

    while (!WindowShouldClose()) {
        // Clear scratch arena at the start of every frame
        arena_reset(&frameArena);

        BeginDrawing();
            ClearBackground((Color){ 20, 20, 25, 255 });

            // -----------------------------------------------------------------
            // SCENARIO 1: LIFO NESTED RESPECT CONCEPT (Frame Arena)
            // Both outerShape and innerShape share 'frameArena'.
            // Because arena temp scopes act as a stack, the LAST shape begun
            // MUST be the FIRST shape ended (LIFO).
            // -----------------------------------------------------------------

            // [STEP 1] Begin Outer Shape: Shield Badge (5 Vertices)
            ShapeBuilder outerShape;
            Shape_Begin(&outerShape, &frameArena, 5);
            Shape_Vertex(&outerShape, 130, 120); // Top-Left
            Shape_Vertex(&outerShape, 270, 120); // Top-Right
            Shape_Vertex(&outerShape, 270, 210); // Mid-Right Wall
            Shape_Vertex(&outerShape, 200, 310); // Bottom Tip
            Shape_Vertex(&outerShape, 130, 210); // Mid-Left Wall

            // [STEP 2] Begin Inner Shape BEFORE outerShape has ended!
            // Inner shape: Emblem Gem Diamond (4 Vertices)
            ShapeBuilder innerShape;
            Shape_Begin(&innerShape, &frameArena, 4);
            Shape_Vertex(&innerShape, 200, 150); // Top
            Shape_Vertex(&innerShape, 235, 200); // Right
            Shape_Vertex(&innerShape, 200, 250); // Bottom
            Shape_Vertex(&innerShape, 165, 200); // Left

            // -----------------------------------------------------------------
            // LIFO RULE: innerShape MUST BE ENDED FIRST!
            // -----------------------------------------------------------------

            // [STEP 3] Correct: End innerShape first (Pops inner scope cleanly)
            Shape_EndStrip(&innerShape, SHAPE_CLOSE, GOLD);

            // [STEP 4] Correct: End outerShape second (Pops outer scope cleanly)
            Shape_EndPath(&outerShape, SHAPE_CLOSE, 5.0f, RED, MAROON);


            // -----------------------------------------------------------------
            // SCENARIO 2: Baking to Persistent Arena
            // Persistent Shape: Mountain / Monolith Peak (5 Vertices)
            // -----------------------------------------------------------------
            if (savedPath == NULL) {
                ShapeBuilder persistentBuilder;
                Shape_Begin(&persistentBuilder, &frameArena, 5);
                Shape_Vertex(&persistentBuilder, 500, 320); // Base Left
                Shape_Vertex(&persistentBuilder, 700, 320); // Base Right
                Shape_Vertex(&persistentBuilder, 670, 220); // Right Ridge
                Shape_Vertex(&persistentBuilder, 600, 100); // Mountain Peak
                Shape_Vertex(&persistentBuilder, 530, 220); // Left Ridge

                // Copies vertices out of frameArena into persistentArena before scope cleanup
                savedPath = Shape_EndToComplexPath(&persistentBuilder, &persistentArena, 6.0f);
            }

            // -----------------------------------------------------------------
            // RENDER PERSISTENT PATH & UI LABELS
            // -----------------------------------------------------------------
            if (savedPath != NULL) {
                // Renders the baked ComplexPath stored in persistentArena
                ComplexPath_Draw(savedPath); 
                DrawText("Persistent ComplexPath Baked & Rendered!", 470, 350, 14, GREEN);
            }

            DrawText("LIFO Nested Allocation (Frame Arena)", 70, 50, 16, RAYWHITE);
            DrawText("Outer: Shield | Inner: Gem", 95, 330, 14, GRAY);

            DrawText("Baked Asset (Persistent Arena)", 480, 50, 16, RAYWHITE);
            DrawText("Yellow Gem & Red Shield respected LIFO nesting order!", 20, 560, 16, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}