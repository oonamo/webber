#include <argparse/argparse.hpp>
#include <exception>
#include <memory>

#ifdef WEBBER_USE_DEV_PATHS
#define WEBBER_DEV_CONFIG_FILE "./resources/config.conf"
#endif

#include "config.h"
#include "layout.h"
#include "raylib.h"
#include "state.h"

#define INIT_QUERY_CAP 20

#define LOG_LEVEL LOG_DEBUG

#define PROG_NAME "Webber"

#define DEFAULT_QUERY "https://www.google.com/search?&q="

int main(int argc, char *argv[])
{
    // argparse::ArgumentParser program(PROG_NAME);
    // program.add_argument("--type")
    //     .required()
    //     .help("Type of search")
    //     .metavar("TYPE");
    //
    // try
    // {
    //     program.parse_args(argc, argv);
    // }
    // catch (const std::exception &err)
    // {
    //     std::cerr << err.what() << std::endl;
    //     std::cerr << program;
    //     std::exit(1);
    // }

    std::string config_path = Config::GetConfigPath();
    Config config(config_path);

    Color cursor_bg;
    Color cursor_fg;
    Color background_color;
    Color placeholder_color;
    std::string placeholder_text;
    int border_thickness;
    Color search_text_color;
    Color border_color;

    try
    {
        cursor_bg = config.GetValue<Color>("cursor_bg");
        cursor_fg = config.GetValue<Color>("cursor_fg");
        background_color = config.GetValue<Color>("background_color");
        placeholder_color = config.GetValue<Color>("placeholder_color");
        placeholder_text = config.GetValue<std::string>("placeholder_text");
        border_thickness = config.GetValue<int>("border_thickness");
        search_text_color = config.GetValue<Color>("search_text_color");
        border_color = config.GetValue<Color>("border_color");
    }
    catch (std::bad_any_cast const &ex)
    {
        std::cerr << ex.what() << std::endl;
        std::exit(1);
    }
    catch (std::bad_variant_access const &ex)
    {
        std::cerr << ex.what() << std::endl;
        std::exit(1);
    }

    SetTraceLogLevel(LOG_ALL);

    State state;

    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_BORDERLESS_WINDOWED_MODE);
    InitWindow(0, 0, "Webber");
    SetWindowFocused();
    int monitor = GetCurrentMonitor();

    int monitor_width = GetMonitorWidth(monitor);
    int monitor_height = GetMonitorHeight(monitor);

    int win_width;
    int win_height;

    SetWindowPosition(monitor_width / 4, monitor_height / 2);

    Vector2 pos = {static_cast<float>(win_width / 2.0),
                   static_cast<float>(win_height / 2.0)};
    Color green = {20, 160, 133, 255};

    bool should_exit = false;

    Rectangle container_rect;

    container_rect.x = 0;
    container_rect.y = 0;

    // if (program.get<std::string>("--type") == "query")
    // {
    win_width = monitor_width * 0.5;
    win_height = 60;
    container_rect.width = static_cast<float>(win_width);
    container_rect.height = static_cast<float>(win_height);
    // }
    // else
    // {
    //     win_width = monitor_width * 0.5;
    //     win_height = monitor_width * 0.2;
    //     container_rect.width = static_cast<float>(win_width);
    //     container_rect.height = static_cast<float>(win_height * 0.4);
    // }

    SetWindowSize(win_width, win_height);
    Webber::TextBoxFontConfig font_config(GetFontDefault(), 30, 1.0f);

    auto TextBoxContainer = std::make_shared<Webber::Container>(container_rect);

    TextBoxContainer->SetColor(background_color);
    TextBoxContainer->SetBorderThickness(border_thickness);
    TextBoxContainer->SetBorderColor(border_color);

    auto TextBox = std::make_shared<Webber::TextBox>(
        TextBoxContainer, font_config, state.GetQueryRef(), placeholder_text);

    TextBox->SetPadding(50);
    TextBox->SetCursorType(Webber::TextBox::CursorType::Bar);
    TextBox->SetMargin(40);
    TextBox->SetColor(search_text_color);
    TextBox->SetPlaceholderColor(placeholder_color);
    TextBox->SetCursorForeground(cursor_fg);
    TextBox->SetCursorBackground(cursor_bg);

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

    return 0;
}
