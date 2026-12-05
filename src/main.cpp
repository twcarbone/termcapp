#include <iostream>

#include "window.h"

void run()
{
    Root* pRoot = new Root();

    Window* pWin1 = new Window(pRoot, { 1, 10, 3, 3 });
    Window* pWin2 = new Window(pRoot, { 1, 10, 4, 3 });

    pRoot->put("Line 1", 0, 0);
    pRoot->put("Line 2", 1, 0);

    pWin1->put("Window 1", 0, 0, A_REVERSE);

    pWin2->put("0123456789", 0, 0, A_UNDERLINE | A_BLINK);

    Window* pWin3 = new Window(pRoot, { 5, 50, 10, 10 });
    Window* pWin4 = new Window(pWin3, { 1, 40, 2, 10 });
    pWin4->put("Window 4 is derived from window 3", 0, 0);

    Row* pRow = new Row(pRoot, { 1, 30, 6, 1 }, { 10, 10, 10 });
    pRow->put(0, "|01234567|", 0, 0, A_ITALIC);
    pRow->put(1, "|01234567|", 0, 0, A_REVERSE);
    pRow->put(2, "|01234567|", 0, 0, A_BOLD | A_UNDERLINE);

    Grid* pGrid = new Grid(pRoot, { 3, 9, 16, 0 }, 3, { 3, 3, 3 });
    pGrid->put(0, 0, "0,0");
    pGrid->put(1, 1, "1,1");
    pGrid->put(2, 2, "2,2");

    pRoot->refresh();

    bool bRunning = true;
    while (bRunning)
    {
        const int ch = pRoot->getkey();

        switch (ch)
        {
            case 'q':
                bRunning = false;
                break;
        }
    }

    delete pRoot;
}

int main()
{
    try
    {
        run();
    }
    catch (const std::logic_error& e)
    {
        endwin();
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
