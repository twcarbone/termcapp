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
// Grid

Grid::Grid(Window* apParent, const BBox& acBbox, size_t anRows, std::vector<int> alColWidths) :
    Window(apParent, acBbox),
    m_nRows { anRows },
    m_nCols { alColWidths.size() }
{
    for (int row_i = 0; row_i < static_cast<int>(anRows); row_i++)
    {
        int maxx = 0;
        for (int lnWidth : alColWidths)
        {
            [[maybe_unused]] Window* pWindow = new Region(this, { 1, lnWidth, row_i, maxx });
            maxx += lnWidth;
        }
    }
}

Region* Grid::cell(size_t anRow, size_t anCol)
{
    assert_row_exists(anRow);
    assert_col_exists(anCol);

    //      { 0, 1, 2, 3, 4, 5, 6, 7, 8 }
    // row:   0        1        2
    // col:   0  1  2  0  1  2  0  1  2
    //                       ^             => cell(1, 2)
    //
    //                                     i = (row * cols) + col
    //                                     5 = (1   * 3   ) + 2

    return static_cast<Region*>(m_lChildren[anRow * m_nCols + anCol]);
}

void Grid::set_row_style(size_t anRow, Style acStyle)
{
    for (size_t col_i = 0; col_i < m_nCols; col_i++)
    {
        cell(anRow, col_i)->set_style(acStyle);
    }
}

void Grid::set_col_style(size_t anCol, Style acStyle)
{
    for (size_t row_i = 0; row_i < m_nCols; row_i++)
    {
        cell(row_i, anCol)->set_style(acStyle);
    }
}

void Grid::assert_row_exists(size_t anRow)
{
    if (anRow > m_nRows - 1)
    {
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - attempt to access row index "
                               + std::to_string(anRow) + " that exceeds size (" + std::to_string(m_nRows)
                               + ")");
    }
}

void Grid::assert_col_exists(size_t anCol)
{
    if (anCol > m_nCols - 1)
    {
        throw std::logic_error(std::string(__PRETTY_FUNCTION__) + " - attempt to access column index "
                               + std::to_string(anCol) + " that exceeds size (" + std::to_string(m_nCols)
                               + ")");
    }
}
