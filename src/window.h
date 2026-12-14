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

/**
 *  SYNOPSIS
 *
 *      A Window is non-drawable screen area.
 *
 *  REFRESHING
 *
 *      refresh()       Mark this window and all child windows (recursively) for
 *                      refreshing, then perform one redraw operation.
 */
class Window
{
public:
    virtual ~Window();

    const BBox& bbox() const;

    void refresh();

protected:
    Window();
    Window(Window* parent, const BBox& box);

    Root* root();

    std::vector<Window*> m_lChildren;

    WINDOW* m_pWINDOW;
    Window* m_pParent;
    BBox m_cBBox;

private:
    void do_refresh();
};

/**
 *  SYNOPSIS
 *
 *      A Region is a drawable window.
 *
 *  WRITING TEXT
 *
 *      put(i, y, x)                Write `i` at `y`, `x` in this window.
 *      put(d, y, x, format)        Write `d` at `y`, `x` in this window using `format`.
 *      put(s, y, x)                Write `s` at `y`, `x` in this window.
 *
 *  STYLING
 *
 *      set_style       Set this window's style. The color pair applies to all
 *                      existing cells and future cell writes. Format and align
 *                      applies only to future cell writes.
 */
class Region : public Window
{
public:
    Region(Window* parent, const BBox& box);
    virtual ~Region() = default;

    void put(int i, size_t y = 0, size_t x = 0);
    void put(double d, size_t y = 0, size_t x = 0, const std::string& format = "%.6f");
    void put(const std::string& s, size_t y = 0, size_t x = 0);

    void set_style(Style style);

protected:
    Region();

    Style m_cStyle;
};

class Root : public Region
{
public:
    Root();
    ~Root();

    int getkey() const;

    ColorRegistry& color_registry();

private:
    ColorRegistry m_cColorRegistry;
};

/**
 *  SYNOPSIS
 *
 *      A horizontal row of regions.
 *
 *  ACCESSORS
 *
 *      cell(i)         Access cell at index `i`.
 */
class Row : public Window
{
public:
    Row(Window* parent, const BBox& bbox, std::vector<int> cols);
    virtual ~Row() = default;

    Region* cell(size_t i);

private:
    void assert_cell_exists(size_t i);
};

/**
 *  SYNOPSIS
 *
 *      A grid of regions.
 *
 *  ACCESSORS
 *
 *      row(row)                Access row at index `row`.
 *      cell(row, col)          Access cell at `row` and `col`.
 */
class Grid : public Window
{
public:
    Grid(Window*, const BBox& bbox, int rows, std::vector<int> cols);
    virtual ~Grid() = default;

    Row* row(size_t row);
    Region* cell(size_t row, size_t col);

private:
    void assert_row_exists(size_t row);
};

#endif  // WINDOW_H
