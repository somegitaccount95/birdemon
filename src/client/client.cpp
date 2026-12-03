#include <emscripten/websocket.h>
#include <emscripten/html5.h>
#include <emscripten.h>
#include <raylib.h>
#include <iostream>

int window_width = 800;
int window_height = 600;

double css_width = 0;
double css_height = 0;

float color_time = 0.0f;

Rectangle rect = (Rectangle) {0, 0, 50, 50};

void sync_window_size(void)
{
    if (emscripten_get_element_css_size("#canvas", &css_width, &css_height) == 0) {
        window_width = (int) css_width;
        window_height = (int) css_height;
        SetWindowSize(window_width, window_height);
    } else {
        TraceLog(LOG_ERROR, "Failed to get canvas size");
    }
}

void mainloop(void) {

    if (IsWindowResized()){
        sync_window_size();
    }

    BeginDrawing();

        ClearBackground(BLACK);

        DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 10, WHITE);
        DrawText(TextFormat("W: %i", window_width), 10, 20, 10, WHITE);
        DrawText(TextFormat("H: %i", window_height), 10, 30, 10, WHITE);

        if (IsKeyDown(KEY_UP)) {
            rect.y -= 200 * GetFrameTime();
        }

        if (IsKeyDown(KEY_DOWN)) {
            rect.y += 200 * GetFrameTime();
        }
        if (IsKeyDown(KEY_LEFT)) {
            rect.x -= 200 * GetFrameTime();
        }

        if (IsKeyDown(KEY_RIGHT)) {
            rect.x += 200 * GetFrameTime();
        }

        color_time += GetFrameTime() * 100;
        DrawRectangleRec(rect, ColorFromHSV((int) color_time, 1, 1));

    EndDrawing();
}

int main(void)
{

    SetConfigFlags(
        FLAG_WINDOW_RESIZABLE | 
        FLAG_MSAA_4X_HINT
    );

    InitWindow(window_width, window_height, "Game");

    emscripten_set_main_loop(
            mainloop, 
            0, // FPS for browser VSYNC
            1 // Keeps main() from finishing asyncronously
    );

    CloseWindow();

    return 0;
}

