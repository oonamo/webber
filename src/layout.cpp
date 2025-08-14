#include "layout.h"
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

Vector2 Container::GetPos() const
{
    return (Vector2){.x = static_cast<float>(this->object.x),
                     .y = static_cast<float>(this->object.y)};
}

int Container::GetPosX() const { return this->object.x; }
int Container::GetPosY() const { return this->object.y; }

void Container::Render(const State &state) const
{
    Color c = this->GetColor();
    Color pink = PINK;
    DrawRectangleRec(this->object, this->GetColor());
}

void Container::Update(State &state) {}

void TextBox::SetPlaceholder(std::string placeholder)
{
    this->placeholder = placeholder;
}
std::string TextBox::GetPlaceholder() { return this->placeholder; }

TextBox::TextBox(std::string placeholder, std::shared_ptr<Container> parent,
                 std::string &text_ref, int padding)
    : placeholder(placeholder), parent(std::move(parent)), text_ref(text_ref)
{
    Rectangle this_rect;
    this->SetPadding(padding);

    this_rect.height = this->parent->GetHeight() - padding;
    this_rect.width = this->parent->GetWidth() - padding;

    this_rect.x = this->parent->GetPosX() + padding;
    this_rect.y = this->parent->GetPosY() + padding;

    this->rect = this_rect;
}

void TextBox::SetPlaceholderColor(Color color)
{
    this->placeholder_color = color;
}

void TextBox::Render(const State &state) const
{
    this->parent->Render(state);
    bool has_overlap = false;
    Vector2 cursor_text_len;
    Rectangle cursor_rect;

    std::string write_text;
    Color color;
    bool has_query = !this->text_ref.empty();

    if (!has_query)
    {
        write_text = this->placeholder;
        color = this->placeholder_color;
    }
    else
    {
        write_text = state.GetQuery();
        color = this->GetColor();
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

    if (has_query)
    {
        cursor_rect.height = text_size.y;
        cursor_rect.width = TEXT_SPACING * 10;
        cursor_rect.y = parent_pos.y + y_margin;

        if (this->cursor_pos != this->text_ref.length())
        {
            std::string cursor_string =
                this->text_ref.substr(0, this->cursor_pos);
            cursor_text_len = MeasureTextEx(font, cursor_string.c_str(),
                                            FONT_SIZE, TEXT_SPACING);
            cursor_rect.x = cursor_text_len.x + parent_pos.x + x_margin;
            has_overlap = true;
        }
        else
        {
            cursor_rect.x = parent_pos.x + x_margin + text_size.x;
        }

        DrawRectangleRec(cursor_rect, ORANGE);

        DrawText(TextFormat("Cursor Pos: %zu", this->cursor_pos),
                 parent_pos.x + x_margin, parent_pos.y + y_margin * 2,
                 FONT_SIZE, WHITE);
    }

    DrawTextEx(font, write_c_str,
               (Vector2){parent_pos.x + x_margin, parent_pos.y + y_margin},
               FONT_SIZE, TEXT_SPACING, color);

    if (has_overlap)
    {
        char overlapped_char[2] = {write_c_str[this->cursor_pos], '\0'};
        DrawTextEx(font, overlapped_char,
                   (Vector2){cursor_rect.x, cursor_rect.y}, FONT_SIZE,
                   TEXT_SPACING, WHITE);

        DrawText(TextFormat("OVERLAP", this->cursor_pos),
                 parent_pos.x + x_margin, parent_pos.y + y_margin * 3,
                 FONT_SIZE, ORANGE);
    }
}

enum MoveDirection
{
    NO_MOVE = -1,
    LEFT,
    RIGHT,
    BEGINNING,
    END,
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
        state.AddToQuery(static_cast<char>(cur_key), this->cursor_pos);
        this->cursor_pos++;
    }

    if ((IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) &&
        IsKeyPressed(KEY_W))
    {
        auto const index_of_last_space = this->text_ref.find_last_of(' ');

        if (index_of_last_space != std::string::npos)
        {
            this->text_ref.erase(text_ref.begin() + index_of_last_space,
                                 text_ref.end());
            this->cursor_pos = index_of_last_space;
        }
        else
        {
            this->text_ref.clear();
            this->cursor_pos = 0;
        }
    }

    if ((IsKeyPressedRepeat(KEY_BACKSPACE) &&
         state.GetBKSPTime() > BKSP_POLL_REPEAT) ||
        IsKeyPressed(KEY_BACKSPACE))

    {
        state.ResetBKSPTime();
        state.PopQuery();
        if (this->cursor_pos != 0)
        {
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
