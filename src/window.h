#ifndef WINDOW_H
#define WINDOW_H

#include <ncurses.h>

struct BBox
{
    int h = 0;
    int w = 0;
    int y = 0;
    int x = 0;
};

class Window
{
public:
    Window(Window* parent, const BBox& box);

    const BBox& bbox() const;

protected:
    Window();

    WINDOW* m_pWINDOW;
    Window* m_pParent;
    BBox m_cBBox;
};

class Root : public Window
{
public:
    Root();
    ~Root();
};

#endif  // WINDOW_H
