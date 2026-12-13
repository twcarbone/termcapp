#include <ncurses.h>

#include <stdexcept>

#include "window.h"

// ******************************************************************************************
// Window

Window::Window() :
    m_pWINDOW { nullptr },
    m_pParent { nullptr },
    m_cBBox {}
{
}

Window::~Window()
{
    delwin(m_pWINDOW);
}

Window::Window(Window* apParent, const BBox& acBbox) :
    m_pParent { apParent },
    m_cBBox { acBbox }
{
    if (acBbox.maxx() > m_pParent->m_cBBox.w || acBbox.maxy() > m_pParent->m_cBBox.h)
    {
        throw std::logic_error("child window " + acBbox.repr() + " exceeds parent "
                               + m_pParent->m_cBBox.repr());
    }

    m_pParent->m_lChildren.push_back(this);
    m_pWINDOW = derwin(m_pParent->m_pWINDOW, m_cBBox.h, m_cBBox.w, m_cBBox.y, m_cBBox.x);
}

const BBox& Window::bbox() const
{
    return m_cBBox;
}

void Window::put(const std::string& asText, size_t anY, size_t anX)
{
    if (asText.size() > static_cast<size_t>(m_cBBox.w))
    {
        throw std::logic_error("Window::put(): text len (" + std::to_string(asText.size())
                               + ") exceeds window width (" + std::to_string(m_cBBox.w) + ")");
    }

    mvwinsstr(m_pWINDOW, anY, anX, std::string(m_cBBox.w, ' ').c_str());
    mvwinsstr(m_pWINDOW, anY, anX, asText.c_str());
}

void Window::set_style(Style acStyle)
{
    // Note: wbkgd(...) turns off existing background attributes, then OR's the
    // new background attributes into the current window.

    m_cStyle = acStyle;

    short lnColorPairId = root()->color_registry().get_color_pair(acStyle.pair);
    wbkgd(m_pWINDOW, COLOR_PAIR(lnColorPairId));
}

void Window::refresh()
{
    do_refresh();
    doupdate();
}

Root* Window::root()
{
    if (m_pParent != nullptr)
    {
        return m_pParent->root();
    }

    return static_cast<Root*>(this);
}

void Window::do_refresh()
{
    wnoutrefresh(m_pWINDOW);

    for (Window* pChild : m_lChildren)
    {
        pChild->do_refresh();
    }
}

// ******************************************************************************************
// Root

Root::Root() :
    Window()
{
    m_pWINDOW = initscr();
    m_pParent = nullptr;
    getmaxyx(m_pWINDOW, m_cBBox.h, m_cBBox.w);
    m_cBBox.x = 0;
    m_cBBox.y = 0;

    cbreak();
    noecho();
    keypad(m_pWINDOW, true);
    curs_set(0);
    refresh();

    start_color();

    // TODO: Check/warn if can_change_color() returns ERR.
}

Root::~Root()
{
    endwin();
}

int Root::getkey() const
{
    return getch();
}

ColorRegistry& Root::color_registry()
{
    return m_cColorRegistry;
}

// ******************************************************************************************
// Row

Row::Row(Window* apParent, const BBox& acBbox, std::vector<int> alColWidths) :
    Window(apParent, acBbox)
{
    int maxx = 0;
    for (int lnWidth : alColWidths)
    {
        [[maybe_unused]] Window* pWindow = new Window(this, { 1, lnWidth, 0, maxx });
        maxx += lnWidth;
    }
}

void Row::put(size_t anIdx, const std::string& asText, size_t anY, size_t anX)
{
    if (anIdx > m_lChildren.size() - 1)
    {
        throw std::logic_error("Row::put(): attempt to access cell index " + std::to_string(anIdx)
                               + " that exceeds size (" + std::to_string(m_lChildren.size()) + ")");
    }

    m_lChildren[anIdx]->put(asText, anY, anX);
}

// ******************************************************************************************
// Grid

Grid::Grid(Window* apParent, const BBox& acBbox, int alRows, std::vector<int> alColWidths) :
    Window(apParent, acBbox)
{
    for (int i = 0; i < alRows; i++)
    {
        [[maybe_unused]] Window* pWin = new Row(this, { 1, acBbox.w, i, 0 }, alColWidths);
    }
}

void Grid::put(size_t anRow, size_t anCol, const std::string& asText, size_t anY, size_t anX)
{
    if (anRow > m_lChildren.size() - 1)
    {
        throw std::logic_error("Grid::put(): attempt to access row index " + std::to_string(anRow)
                               + " that exceeds size (" + std::to_string(m_lChildren.size()) + ")");
    }

    Row* pRow = static_cast<Row*>(m_lChildren[anRow]);
    pRow->put(anCol, asText, anY, anX);
}
