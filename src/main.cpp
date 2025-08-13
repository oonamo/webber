#include "raylib.h"
#include "state.h"
#include "actions.h"
#include "keyboard.h"

#include <argparse/argparse.hpp>

#define INIT_QUERY_CAP 20

#define LOG_LEVEL LOG_DEBUG

int main(void)
{
    SetTraceLogLevel(LOG_LEVEL);
    State state = {0};
    std::string active_query;
    active_query.reserve(INIT_QUERY_CAP);

    state.active_query = active_query;
    state.last_search = std::string();

    InitWindow(0, 0, "Webber");
    SetWindowFocused();
    int monitor = GetCurrentMonitor();

    int monitor_width = GetMonitorWidth(monitor);
    int monitor_height = GetMonitorHeight(monitor);

    int win_width = monitor_width / 2;
    int win_height = monitor_height / 2;

    SetWindowSize(win_width, win_height);
    SetWindowPosition(win_width / 2, win_height / 2);

    Vector2 pos = {static_cast<float>(win_width / 2.0),
                   static_cast<float>(win_height / 2.0)};
    Color green = {20, 160, 133, 255};

    bool should_exit = false;

    while (!WindowShouldClose() && !should_exit)
    {
        BeginDrawing();

        state.time_of_last_bksp += GetFrameTime();
        ClearBackground(RAYWHITE);

        uint8_t requests = HandleKeys(&state);

        if (requests & REQUEST_EXIT)
        {
            TraceLog(LOG_DEBUG, "Exiting...");
            should_exit = true;
        }

        DrawText(state.active_query.c_str(), win_width / 2, win_height / 2, 20,
                 green);

        EndDrawing();
    }

    CloseWindow();
    TraceLog(LOG_DEBUG, "deleted last search");
    return 0;
}
