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
// Region

Region::Region() :
    Window()
{
}

Region::Region(Window* apParent, const BBox& acBbox) :
    Window(apParent, acBbox)
{
}

void Region::put(const std::string& asText, size_t anY, size_t anX)
{
    if (anX + asText.size() > static_cast<size_t>(m_cBBox.w))
    {
        // 0123456789
        //      long text      start + strlen > width
        //                  => 5     + 9      > 10
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - text '" + asText + "' len ("
                               + std::to_string(asText.size()) + ") exceeds window width ("
                               + std::to_string(m_cBBox.w) + ")");
    }

    if (anY >= static_cast<size_t>(m_cBBox.h))
    {
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - text '" + asText + "' y pos ("
                               + std::to_string(anY) + ") exceeds window height (" + std::to_string(m_cBBox.h)
                               + ")");
    }

    switch (m_cStyle.align)
    {
        case Align::CENTER:
            // 0123456789
            //    test      => start = (width - strlen) / 2
            //                 3     = (10    - 4     ) / 2
            //
            // 0123456789
            //   hello      => start = (width - strlen) / 2
            //                 2     = (10    - 5     ) / 2
            //
            //                 Integer divide puts uneven padding on the right.
            mvwinsstr(m_pWINDOW, anY, (m_cBBox.w - asText.size()) / 2, asText.c_str());
            break;
        case Align::RIGHT:
            // 0123456789
            //      hello   => start = width - strlen
            //                 5     = 10    - 5
            mvwinsstr(m_pWINDOW, anY, m_cBBox.w - asText.size(), asText.c_str());
            break;
        case Align::LEFT:
        default:
            mvwinsstr(m_pWINDOW, anY, anX, asText.c_str());
    }
}

void Region::put(int anNum, size_t anY, size_t anX)
{
    put(std::to_string(anNum), anY, anX);
}

void Region::put(double anNum, size_t anY, size_t anX, const std::string& asFormat)
{
    char buffer[50];
    snprintf(buffer, sizeof(buffer), asFormat.c_str(), anNum);
    put(std::string { buffer }, anY, anX);
}

void Region::set_style(Style acStyle)
{
    m_cStyle = acStyle;

    short lnColorPairId = root()->color_registry().get_color_pair(acStyle.pair);
    wbkgd(m_pWINDOW, COLOR_PAIR(lnColorPairId));
    wattrset(m_pWINDOW, static_cast<uint32_t>(acStyle.format));
}

// ******************************************************************************************
// Root

Root::Root() :
    Region()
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
        [[maybe_unused]] Window* pWindow = new Region(this, { 1, lnWidth, 0, maxx });
        maxx += lnWidth;
    }
}

Region* Row::cell(size_t anIdx)
{
    assert_cell_exists(anIdx);

    return static_cast<Region*>(m_lChildren[anIdx]);
}

void Row::assert_cell_exists(size_t anIdx)
{
    if (anIdx > m_lChildren.size() - 1)
    {
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - attempt to access cell index "
                               + std::to_string(anIdx) + " that exceeds size ("
                               + std::to_string(m_lChildren.size()) + ")");
    }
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

Row* Grid::row(size_t anRow)
{
    assert_row_exists(anRow);

    return static_cast<Row*>(m_lChildren[anRow]);
}

Region* Grid::cell(size_t anRow, size_t anCol)
{
    assert_row_exists(anRow);

    return row(anRow)->cell(anCol);
}

void Grid::assert_row_exists(size_t anRow)
{
    if (anRow > m_lChildren.size() - 1)
    {
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - attempt to access row index "
                               + std::to_string(anRow) + " that exceeds size ("
                               + std::to_string(m_lChildren.size()) + ")");
    }
}
