#ifndef _DEFAULTS_H
#define _DEFAULTS_H

#include "raylib.h"
#include <any>
#include <string>

#include <unordered_map>

#define COLOR(r, g, b, a)                                                      \
    (Color) { (r), (g), (b), (a) }

#define STRING(s) std::string((s))

inline const std::unordered_map<std::string, std::any> defaults = {
    {"background_color", COLOR(255, 246, 216, 255)},
    {"placeholder_color", COLOR(127, 111, 26, 255)},
    {"cursor_fg", COLOR(255, 247, 216, 255)},
    {"cursor_bg", COLOR(160, 127, 0, 255)},
    {"border_thickness", 5},
    {"placeholder_text", STRING("Search> ")},
    {"search_text_color", COLOR(0, 0, 0, 255)},
    {"border_color", COLOR(0, 0, 0, 255)},
};

#undef COLOR
#undef STRING

// namespace defaults
// {
// const Color BACKGROUND_COLOR = {
//     .r = 255,
//     .g = 246,
//     .b = 216,
//     .a = 255,
// };
//
// const Color PLACEHOLDER_COLOR = {
//     .r = 127,
//     .g = 111,
//     .b = 26,
//     .a = 255,
// };
//
// const Color CURSOR_FG = {
//     .r = 255,
//     .g = 247,
//     .b = 216,
//     .a = 255,
// };
//
// const Color CURSOR_BG = {
//     .r = 160,
//     .g = 127,
//     .b = 0,
//     .a = 255,
// };
//
// const int BORDER_THICKNESS = 5;
// const std::string PLACEHOLDER_TEXT = "Search";
//
// const Color SEARCH_TEXT_COLOR = {.r = 0, .g = 0, .b = 0, .a = 255};

// } // namespace defaults

#endif
