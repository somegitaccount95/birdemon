#include <emscripten/websocket.h> 
#include <emscripten.h>
#include <raylib.h>
#include <iostream>

int window_width = 800;
int window_height = 600;

double css_width = 0;
double css_height = 0;

float color_time = 0.0f;

Rectangle rect = (Rectangle) {0, 0, 50, 50};

EMSCRIPTEN_WEBSOCKET_T ws = NULL;

EM_BOOL onWsOpen(int eventType, const EmscriptenWebSocketOpenEvent *websocketEvent, void *userData) {
    char message[] = "hello";
    emscripten_websocket_send_binary(websocketEvent->socket, message, sizeof(message));
    return EM_TRUE;
}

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

    EmscriptenWebSocketCreateAttributes websocketAttributes {
        .url = "ws://127.0.0.1:6969",
        .protocols = "binary",
        .createOnMainThread = false
    };

    ws = emscripten_websocket_new(&websocketAttributes);

    if (!ws) {
        std::cout << "Failed to open websocket :(" << std::endl;
    }

    emscripten_websocket_set_onopen_callback(ws, nullptr, onWsOpen);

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

