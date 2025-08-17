#ifndef _LAYOUT_H
#define _LAYOUT_H

#include "raylib.h"
#include "state.h"
#include <memory>
#include <string>
#include <vector>

namespace Webber
{

class Element
{
public:
    virtual void Render(const State &state) const {}
    virtual void Update(State &state) {}

    const Color GetColor() const { return this->color; }
    const Font GetFont() const { return this->font; }
    const int GetPadding() const { return this->padding; }
    const int GetMargin() const { return this->margin; }

    virtual void SetColor(Color color) { this->color = color; };
    virtual void SetFont(Font font) { this->font = font; };
    virtual void SetPadding(int padding) { this->padding = padding; }
    virtual void SetMargin(int margin) { this->margin = margin; }

    virtual ~Element() = default;

private:
    Color color;
    Font font;
    int padding;
    int fontSize;
    int margin;
};

class Container : public Element
{
public:
    Container(int _width, int _height, int _pos_x, int _pos_y);
    Container(Rectangle rect) : object(rect) {}
    Container(const Container &other) { this->object = other.object; }

    virtual void Render(const State &state) const override;
    virtual void Update(State &staet) override;

    void SetWidth(int _width);
    void SetHeight(int _height);
    void SetPos(Vector2 &pos);
    void SetPosX(int x);
    void SetPosY(int y);
    void SetBorderThickness(int t);
    void SetBorderColor(Color color);

    // virtual void SetPadding(int padding) override {}
    // virtual void SetMargin(int margin) override {}

    int GetWidth() const;
    int GetHeight() const;
    Vector2 GetPos() const;
    int GetPosX() const;
    int GetPosY() const;
    int GetBorderThickness() const;
    Color GetBorderColor() const;

private:
    void DrawBorder() const;

    int border_thickness;
    Color border_color;

    Rectangle object;
};

struct TextBoxFontConfig
{
    TextBoxFontConfig() {}
    TextBoxFontConfig(Font font, float size, float spacing)
        : font(font), size(size), spacing(spacing)
    {
    }
    Font font;
    float size;
    float spacing;
};

class TextBox : public Element
{
public:
    enum CursorType
    {
        Box,
        Bar,
    };
    TextBox(std::shared_ptr<Container> parent, TextBoxFontConfig font_cfg,
            std::string &text_ref, std::string placeholder);
    void SetPlaceholder(std::string placeholder);
    void SetPlaceholderColor(Color color);
    void SetFontConfig(TextBoxFontConfig cfg);
    void SetCursorType(CursorType type);
    void SetCursorForeground(Color color);
    void SetCursorBackground(Color color);
    void SetBorderColor(Color color);

    virtual void SetFont(Font font) override;
    virtual void SetPadding(int padding) override;

    std::string GetPlaceholder();
    void Render(const State &state) const override;
    virtual void Update(State &state) override;

    Color GetCursorBackground() const;
    Color GetCursorForeground() const;

private:
    void RenderCursor(const State &state, Vector2 &text_size,
                      Rectangle &cursor_rect) const;
    void UpdateRect();

    std::shared_ptr<Container> parent;

    Color placeholder_color;
    std::string placeholder;

    Color cursor_bg = MAGENTA;
    Color cursor_fg = WHITE;

    Color border_color = BLACK;

    CursorType cursor_type;

    Vector2 font_size_literal;
    TextBoxFontConfig font_config;
    // float font_size;
    // float font_spacing;

    size_t cursor_pos = 0;
    std::string &text_ref;
    Rectangle inner_rect;
    Rectangle rect;
};

class Layout
{
public:
    void Render(const State &staet);
    void AddComponent(std::shared_ptr<Element> element);

    void Update(State &staet);

    ~Layout() = default;

private:
    std::vector<std::shared_ptr<Element>> components;
};

} // namespace Webber

#endif
