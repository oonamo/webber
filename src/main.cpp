#include "raylib.h"
#include "state.h"

#include "layout.h"
#include <argparse/argparse.hpp>
#include <exception>
#include <memory>
#include <toml++/toml.hpp>

#define INIT_QUERY_CAP 20

#define LOG_LEVEL LOG_DEBUG

#define PROG_NAME "Webber"

#define DEFAULT_QUERY "https://www.google.com/search?&q="

int main(int argc, char *argv[])
{
    argparse::ArgumentParser program(PROG_NAME);
    program.add_argument("--type")
        .required()
        .help("Type of search")
        .metavar("TYPE");

    try
    {
        program.parse_args(argc, argv);
    }
    catch (const std::exception &err)
    {
        std::cerr << err.what() << std::endl;
        std::cerr << program;
        std::exit(1);
    }

    SetTraceLogLevel(LOG_ALL);

    State state;

    InitWindow(0, 0, "Webber");
    SetWindowFocused();
    int monitor = GetCurrentMonitor();

    int monitor_width = GetMonitorWidth(monitor);
    int monitor_height = GetMonitorHeight(monitor);

    int win_width = monitor_width * 0.5;
    int win_height = monitor_height * 0.2;

    SetWindowSize(win_width, win_height);
    SetWindowPosition(monitor_width / 4, monitor_height / 2);

    Vector2 pos = {static_cast<float>(win_width / 2.0),
                   static_cast<float>(win_height / 2.0)};
    Color green = {20, 160, 133, 255};

    bool should_exit = false;

    Rectangle rect = {
        .x = 0,
        .y = 0,
        .width = static_cast<float>(win_width),
        .height = static_cast<float>(win_height * 0.4),
    };

    Webber::TextBoxFontConfig font_config(GetFontDefault(), 30, 1.0f);

    auto TextBoxContainer = std::make_shared<Webber::Container>(rect);

    TextBoxContainer->SetColor(PINK);
    auto TextBox = std::make_shared<Webber::TextBox>(
        "Search", TextBoxContainer, Webber::TextBox::CursorType::Box,
        state.GetQueryRef(), 50, font_config);
    TextBox->SetCursorType(Webber::TextBox::CursorType::Bar);
    TextBox->SetMargin(40);
    TextBox->SetColor(BLACK);
    TextBox->SetPlaceholderColor(GREEN);

    Webber::Layout Layout;
    Layout.AddComponent(TextBox);

    while (!WindowShouldClose() && !should_exit)
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        state.AddFrameTime(GetFrameTime());

        Layout.Render(state);
        Layout.Update(state);

        if (state.ShouldExit())
        {
            TraceLog(LOG_DEBUG, "Exiting...");
            should_exit = true;
        }

        EndDrawing();
    }
    CloseWindow();

    std::string query = state.GetQuery();
    if (state.DidEnter() && !query.empty())
    {
        std::string web_query = DEFAULT_QUERY;
        web_query.append(query);
        OpenURL(web_query.c_str());
    }

    TraceLog(LOG_DEBUG, "deleted last search");
    return 0;
}
