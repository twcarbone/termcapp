#include "window.h"

int main()
{
    Root* pRoot = new Root();

    Window* pWin1 = new Window(pRoot, { 1, 10, 3, 3 });
    Window* pWin2 = new Window(pRoot, { 1, 10, 4, 3 });

    pRoot->writeln("Line 1", 0, 0);
    pRoot->writeln("Line 2", 1, 0);

    pWin1->writeln("Window 1", 0, 0, A_REVERSE);

    pWin2->writeln("0123456789", 0, 0, A_UNDERLINE | A_BLINK);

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

    return 0;
}
