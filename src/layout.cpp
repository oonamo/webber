#include "layout.h"
#include "motions.h"
#include "raylib.h"
using namespace Webber;

#ifndef BKSP_POLL_SINGLE
#define BKSP_POLL_SINGLE 0.2
#endif

#ifndef BKSP_POLL_REPEAT
#define BKSP_POLL_REPEAT 0.05
#endif

#ifndef MOVE_POLL_SINGLE
#define MOVE_POLL_SINGLE BKSP_POLL_SINGLE
#endif

#ifndef MOVE_POLL_REPEAT
#define MOVE_POLL_REPEAT BKSP_POLL_REPEAT
#endif

Container::Container(int _width, int _height, int _pos_x, int _pos_y)
{
    this->object = {
        .x = static_cast<float>(_pos_x),
        .y = static_cast<float>(_pos_y),
        .width = static_cast<float>(_width),
        .height = static_cast<float>(_height),
    };
}

int Container::GetHeight() const { return this->object.height; }
int Container::GetWidth() const { return this->object.width; }

void Container::SetHeight(int _height) { this->object.height = _height; }
void Container::SetWidth(int _width) { this->object.width = _width; }

void Container::SetPos(Vector2 &pos)
{
    this->object.x = pos.x;
    this->object.y = pos.y;
}
void Container::SetPosX(int x) { this->object.x = x; }
void Container::SetPosY(int y) { this->object.y = y; }
void Container::SetBorderThickness(int t) { this->border_thickness = t; };
void Container::SetBorderColor(Color color) { this->border_color = color; }

Vector2 Container::GetPos() const
{
    return (Vector2){.x = static_cast<float>(this->object.x),
                     .y = static_cast<float>(this->object.y)};
}

int Container::GetPosX() const { return this->object.x; }
int Container::GetPosY() const { return this->object.y; }
int Container::GetBorderThickness() const { return this->border_thickness; }
Color Container::GetBorderColor() const { return this->border_color; }

void Container::Render(const State &state) const
{
    Color c = this->GetColor();
    Color pink = PINK;
    DrawRectangleRec(this->object, this->GetColor());

    this->DrawBorder();
}

void Container::DrawBorder() const
{
    if (this->border_thickness <= 0)
    {
        return;
    }

    const int thickness = this->border_thickness;

    Rectangle vertical_border = {
        .x = this->object.x,
        .y = static_cast<float>(thickness + this->object.y),
        .width = static_cast<float>(thickness),
        .height = this->object.height - 2 * thickness,
    };

    DrawRectangleRec(vertical_border, this->border_color);
    vertical_border.x += this->object.width - thickness;
    DrawRectangleRec(vertical_border, this->border_color);

    Rectangle horizantal_border = {.x = static_cast<float>(this->object.x),
                                   .y = this->object.y,
                                   .width = this->object.width,
                                   .height = static_cast<float>(thickness)};
    DrawRectangleRec(horizantal_border, this->border_color);
    horizantal_border.y += this->object.height - thickness;
    DrawRectangleRec(horizantal_border, this->border_color);
};

void Container::Update(State &state) {}

void TextBox::SetPlaceholder(std::string placeholder)
{
    this->placeholder = placeholder;
}
std::string TextBox::GetPlaceholder() { return this->placeholder; }

TextBox::TextBox(std::shared_ptr<Container> parent, TextBoxFontConfig font_cfg,
                 std::string &text_ref, std::string placeholder)
    : parent(std::move(parent)), text_ref(text_ref), font_config(font_cfg),
      placeholder(placeholder)
{
    this->SetFont(font_config.font);
    this->UpdateRect();
}

void TextBox::UpdateRect()
{
    int border_thickness = this->parent->GetBorderThickness();
    int padding = this->GetPadding();

    this->SetFont(font_config.font);
    this->rect.height =
        this->parent->GetHeight() - 2 * border_thickness - padding;
    this->rect.width =
        this->parent->GetWidth() - 2 * border_thickness - padding;
    this->rect.x = this->parent->GetPosX() + border_thickness - padding;
    this->rect.y = this->parent->GetPosY() + border_thickness - padding;
}

void TextBox::SetPadding(int padding)
{
    Element::SetPadding(padding);
    UpdateRect();
}

void TextBox::SetCursorType(CursorType type) { this->cursor_type = type; }
void TextBox::SetCursorForeground(Color color) { this->cursor_fg = color; }
void TextBox::SetCursorBackground(Color color) { this->cursor_bg = color; }

Color TextBox::GetCursorBackground() const { return this->cursor_bg; }
Color TextBox::GetCursorForeground() const { return this->cursor_fg; }

void TextBox::SetFont(Font font)
{
    Element::SetFont(font);
    static const char TEST_CHAR = 'T';
    static const char TEST_STRING[2] = {TEST_CHAR, '\0'};
    TextBoxFontConfig cfg = this->font_config;
    this->font_size_literal =
        MeasureTextEx(font, TEST_STRING, cfg.size, cfg.spacing);
}

void TextBox::SetPlaceholderColor(Color color)
{
    this->placeholder_color = color;
}

void TextBox::RenderCursor(const State &state, Vector2 &text_size,
                           Rectangle &cursor_rect) const
{
    static const float CURSOR_MULTIPLIER = 0.2;
    if (state.GetQuery().empty())
    {
        return;
    }

    cursor_rect.height =
        this->font_size_literal.y * (1 + 2 * CURSOR_MULTIPLIER);
    cursor_rect.width = this->font_size_literal.x;
    if (this->cursor_type == TextBox::CursorType::Bar)
    {
        cursor_rect.width *= 0.3;
    }

    Vector2 parent_pos = this->parent->GetPos();
    Vector2 cursor_text_len;

    int x_margin = 40;
    int y_margin = (parent->GetHeight() - text_size.y) / 2;
    cursor_rect.y = parent_pos.y + y_margin - CURSOR_MULTIPLIER * text_size.y;

    if (this->cursor_pos != this->text_ref.length())
    {
        std::string cursor_string = this->text_ref.substr(0, this->cursor_pos);
        cursor_text_len =
            MeasureTextEx(this->GetFont(), cursor_string.c_str(),
                          this->font_config.size, this->font_config.spacing);
        cursor_rect.x = cursor_text_len.x + parent_pos.x + x_margin;
    }
    else
    {
        cursor_rect.x = parent_pos.x + x_margin + text_size.x;
    }

    if (this->cursor_type == CursorType::Bar)
    {
        cursor_rect.x += this->font_config.spacing;
    }

    DrawRectangleRec(cursor_rect, this->cursor_bg);

    // HACK: Restore y posistion for TextBox::Render function overlap handling
    cursor_rect.y = parent_pos.y + y_margin;
}

void TextBox::Render(const State &state) const
{
    this->parent->Render(state);
    bool has_overlap = false;
    Vector2 cursor_text_len;
    Rectangle cursor_rect;

    std::string write_text;
    Color text_color;
    bool has_query = !this->text_ref.empty();

    if (!has_query)
    {
        write_text = this->placeholder;
        text_color = this->placeholder_color;
    }
    else
    {
        write_text = state.GetQuery();
        text_color = this->GetColor();
    }

    Vector2 parent_pos = parent->GetPos();
    int parent_height = parent->GetHeight();
    int parent_width = parent->GetWidth();
    Font font = GetFontDefault();

    const char *write_c_str = write_text.c_str();
    static const int FONT_SIZE = 30;
    static const int TEXT_SPACING = 1.0f;
    Vector2 text_size =
        MeasureTextEx(font, write_c_str, FONT_SIZE, TEXT_SPACING);

    int y_margin = (parent_height - text_size.y) / 2;
    int x_margin = 40;

    this->RenderCursor(state, text_size, cursor_rect);
    has_overlap = this->cursor_pos != this->text_ref.length();

    DrawTextEx(font, write_c_str,
               (Vector2){parent_pos.x + x_margin, parent_pos.y + y_margin},
               FONT_SIZE, TEXT_SPACING, text_color);

    if (has_overlap && this->cursor_type == CursorType::Box)
    {
        char overlapped_char[2] = {write_c_str[this->cursor_pos], '\0'};
        DrawTextEx(font, overlapped_char,
                   (Vector2){cursor_rect.x, cursor_rect.y}, FONT_SIZE,
                   TEXT_SPACING, this->cursor_fg);
    }
}

enum MoveDirection
{
    NO_MOVE = -1,
    LEFT,
    RIGHT,
    BEGINNING,
    END,

    PREV_WORD,
    NEXT_WORD,
};

static size_t HandleMove(State &state)
{
    if ((IsKeyPressedRepeat(KEY_LEFT) &&
         state.GetBKSPTime() > MOVE_POLL_REPEAT) ||
        IsKeyPressed(KEY_LEFT))
    {
        return MoveDirection::LEFT;
    }

    if ((IsKeyPressedRepeat(KEY_RIGHT) &&
         state.GetBKSPTime() > MOVE_POLL_REPEAT) ||
        IsKeyPressed(KEY_RIGHT))
    {
        return MoveDirection::RIGHT;
    }

    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_A))
    {
        return MoveDirection::BEGINNING;
    }

    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_E))
    {
        return MoveDirection::END;
    }

    return MoveDirection::NO_MOVE;
}

void TextBox::Update(State &state)
{
    int cur_key;

    // TODO: Should this be done last?
    while ((cur_key = GetCharPressed()) != 0)
    {
        if (cur_key != '.')
        {
            state.AddToQuery(static_cast<char>(cur_key), this->cursor_pos);
            this->cursor_pos++;
        }
    }

    if (IsKeyPressed(KEY_PERIOD))
    {
        TraceLog(LOG_DEBUG, "Current char: %c, pos %zu",
                 this->text_ref[this->cursor_pos - 1], this->cursor_pos);
    }

    if (this->cursor_pos != 0 && !this->text_ref.empty() &&
        (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_B)))
    {
        auto start_of_cword =
            find_beginning_cword_or_prev(this->text_ref, this->cursor_pos - 1);

        if (start_of_cword == std::string::npos)
        {
            this->cursor_pos = 0;
        }
        else
        {
            this->cursor_pos = start_of_cword;
        }
    }

    if (this->cursor_pos != this->text_ref.length() &&
        !this->text_ref.empty() &&
        (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_F)))
    {
        auto start_of_next_word =
            find_beginning_next_word(this->text_ref, this->cursor_pos + 1);

        if (start_of_next_word == std::string::npos)
        {
            this->cursor_pos = this->text_ref.length();
        }
        else
        {
            this->cursor_pos = start_of_next_word;
        }
    }

    // Allow for repeat polling
    if (!this->text_ref.empty() &&
        (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) &&
        IsKeyPressed(KEY_W))
    {
        auto start_of_cword =
            find_beginning_cword_or_prev(this->text_ref, this->cursor_pos - 1);
        size_t start;
        size_t end = this->cursor_pos - 1;

        if (start_of_cword == std::string::npos)
        {
            start = 0;
        }
        else
        {
            start = start_of_cword;
        }

        this->text_ref.erase(start, end - start + 1);
        this->cursor_pos = start;
    }

    if ((IsKeyPressedRepeat(KEY_BACKSPACE) &&
         state.GetBKSPTime() > BKSP_POLL_REPEAT) ||
        IsKeyPressed(KEY_BACKSPACE))
    {
        state.ResetBKSPTime();
        if (this->cursor_pos != 0)
        {
            state.PopQuery(this->cursor_pos);
            this->cursor_pos--;
        }
    }

    size_t move_direction = HandleMove(state);

    switch (move_direction)
    {
    case MoveDirection::LEFT:
        if (this->cursor_pos != 0)
        {
            this->cursor_pos--;
        }
        break;
    case MoveDirection::RIGHT:
        if (this->cursor_pos != this->text_ref.length())
        {
            this->cursor_pos++;
        }
        break;
    case MoveDirection::BEGINNING:
        this->cursor_pos = 0;
        break;
    case MoveDirection::END:
        this->cursor_pos = this->text_ref.length();
        break;
    default:
        break;
    }

    if (move_direction != MoveDirection::NO_MOVE)
    {
        state.ResetMoveTime();
    }

    if (IsKeyPressed(KEY_ENTER) && !state.GetQueryRef().empty())
    {
        state.RequestExit();
    }
}

void Layout::Render(const State &state)
{
    for (const auto &component : this->components)
    {
        component->Render(state);
    }
}

void Layout::Update(State &state)
{
    for (const auto &component : this->components)
    {
        component->Update(state);
    }
}

void Layout::AddComponent(std::shared_ptr<Element> element)
{
    this->components.push_back(std::move(element));
}
