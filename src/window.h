#ifndef WINDOW_H
#define WINDOW_H

#include <ncurses.h>

#include <sstream>
#include <string>
#include <vector>

struct BBox
{
    int h = 0;
    int w = 0;
    int y = 0;
    int x = 0;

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

class Window
{
public:
    Window(Window* parent, const BBox& box);
    ~Window();

    const BBox& bbox() const;

    void refresh();

    void writeln(const std::string& text, size_t y, size_t x, int attr = 0);

protected:
    Window();

    std::vector<Window*> m_lChildren;

    WINDOW* m_pWINDOW;
    Window* m_pParent;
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
};

class Row : public Window
{
public:
    Row(Window* parent, const BBox& bbox, std::vector<int> cols);
    ~Row();

    void writeln(size_t idx, const std::string& text, size_t y, size_t x, int attr = 0);
};

class Grid : public Window
{
public:
    Grid(Window*, const BBox& bbox, int rows, std::vector<int> cols);
    ~Grid();

    void writeln(size_t row, size_t col, const std::string& text, int attr = 0, size_t y = 0, size_t x = 0);
};

#endif  // WINDOW_H
