#ifndef _WIN32
#error Not yet supported for platforms other then windows!
#endif

#include "actions.h"
#include "keyboard.h"
#include "raylib.h"
#include "state.h"
#include "stringer.h"
#include <stdint.h>

#define INIT_QUERY_CAP 20

#define LOG_LEVEL LOG_DEBUG

int main(void)
{
    SetTraceLogLevel(LOG_LEVEL);
    State state = {0};

    state.active_query = StringWithCapacity(INIT_QUERY_CAP);
    state.last_search = NULL;

    InitWindow(0, 0, "Webber");
    SetWindowFocused();
    int monitor = GetCurrentMonitor();

    int monitor_width = GetMonitorWidth(monitor);
    int monitor_height = GetMonitorHeight(monitor);

    int win_width = monitor_width / 2;
    int win_height = monitor_height / 2;

    SetWindowSize(win_width, win_height);
    SetWindowPosition(win_width / 2, win_height / 2);

    Vector2 pos = {win_width / 2.0, win_height / 2.0};
    Color green = {20, 160, 133, 255};

    while (!WindowShouldClose())
    {
        BeginDrawing();
        state.time_of_last_bksp += GetFrameTime();
        ClearBackground(RAYWHITE);

        if (state.is_minimized)
        {
            goto end_draw;
        }

        uint8_t requests = HandleKeys(&state);

        if (requests & REQUEST_MINIMIZE)
        {
            // if (!IsWindowHidden())
            // {
            // SetWindowState(FLAG_WINDOW_HIDDEN);
            // MinimizeWindow();
            // }
            // state.is_minimized = true;
            // TraceLog(LOG_INFO, "is minimized!\n");
        }

        DrawText(state.active_query->rawstr, win_width / 2, win_height / 2, 20,
                 green);

    end_draw:
        EndDrawing();
    }

    CloseWindow();

    StringDestroy(state.active_query);
    TraceLog(LOG_DEBUG, "deleted active query");
    StringDestroy(state.last_search);
    TraceLog(LOG_DEBUG, "deleted last search");
    return 0;
}
