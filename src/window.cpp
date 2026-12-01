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
    m_pParent->m_lChildren.push_back(this);
    m_pWINDOW = derwin(m_pParent->m_pWINDOW, m_cBBox.h, m_cBBox.w, m_cBBox.y, m_cBBox.x);
}

const BBox& Window::bbox() const
{
    return m_cBBox;
}

void Window::writeln(const std::string& asText, size_t anY, size_t anX, int anAttr)
{
    if (asText.size() > static_cast<size_t>(m_cBBox.w))
    {
        throw std::logic_error("Window::writeln(): text len (" + std::to_string(asText.size())
                               + ") exceeds window width (" + std::to_string(m_cBBox.w) + ")");
    }

    wattrset(m_pWINDOW, anAttr);
    mvwinsstr(m_pWINDOW, anY, anX, std::string(m_cBBox.w, ' ').c_str());
    mvwinsstr(m_pWINDOW, anY, anX, asText.c_str());
}

void Window::refresh()
{
    for (Window* pChild : m_lChildren)
    {
        wnoutrefresh(pChild->m_pWINDOW);
    }

    wnoutrefresh(m_pWINDOW);
    doupdate();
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
}

Root::~Root()
{
    for (Window* pChild : m_lChildren)
    {
        delete pChild;
    }

    endwin();
}

int Root::getkey() const
{
    return getch();
}
