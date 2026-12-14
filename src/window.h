#ifndef WINDOW_H
#define WINDOW_H

#include <ncurses.h>

#include <sstream>
#include <string>
#include <vector>

#include "color_registry.h"
#include "style.h"

struct BBox
{
    int h = 0;  // terminal rows
    int w = 0;  // terminal columns
    int y = 0;  // 0-based start row, measured from top of parent
    int x = 0;  // 0-based start column, measured from left of parent

    int maxx() const
    {
        return x + w;
    }

    int maxy() const
    {
        return y + h;
    }

    std::string repr() const
    {
        std::stringstream ss;
        ss << "<BBox h=" << h << " w=" << w << " y=" << y << " x=" << x << ">";
        return ss.str();
    }
};

class Root;

class Window
{
public:
    Window(Window* parent, const BBox& box);
    ~Window();

    const BBox& bbox() const;

    /**
     *  REFRESHING
     *
     *      refresh         Mark this window and all child windows (recursively) for
     *                      refreshing, then perform one redraw operation.
     */
    void refresh();

    /**
     *  WRITING TEXT
     *
     *      put(i, y, x)                Write `i` at `y`, `x` in this window.
     *      put(d, y, x, format)        Write `d` at `y`, `x` in this window using `format`.
     *      put(s, y, x)                Write `s` at `y`, `x` in this window.
     */
    void put(int i, size_t y = 0, size_t x = 0);
    void put(double d, size_t y = 0, size_t x = 0, const std::string& format = "%.6f");
    void put(const std::string& s, size_t y = 0, size_t x = 0);

    /**
     *  STYLING
     *
     *      set_style       Set this window's style. The color pair applies to all
     *                      existing cells and future cell writes. Format and align
     *                      applies only to future cell writes.
     */
    void set_style(Style style);

protected:
    Window();

    Root* root();

    std::vector<Window*> m_lChildren;

    WINDOW* m_pWINDOW;
    Window* m_pParent;
    Style m_cStyle;
    BBox m_cBBox;

private:
    void do_refresh();
};

class Root : public Window
{
public:
    Root();
    ~Root();

    int getkey() const;

    ColorRegistry& color_registry();

private:
    ColorRegistry m_cColorRegistry;
};

class Row : public Window
{
public:
    Row(Window* parent, const BBox& bbox, std::vector<int> cols);
    virtual ~Row() = default;

    /**
     *  ACCESSORS
     *
     *      cell(i)                 Access cell at index `i`.
     */
    Window* cell(size_t i);

private:
    void assert_cell_exists(size_t i);
};

class Grid : public Window
{
public:
    Grid(Window*, const BBox& bbox, int rows, std::vector<int> cols);
    virtual ~Grid() = default;

    /**
     *  ACCESSORS
     *
     *      row(row)                Access row at index `row`.
     *      cell(row, col)          Access cell at `row` and `col`.
     */
    Row* row(size_t row);
    Window* cell(size_t row, size_t col);

private:
    void assert_row_exists(size_t row);
};

#endif  // WINDOW_H
