#include "window.h"

int main()
{
    Root root = Root();

    root.put("Hello, window!", 0, 0);
    root.put("Press 'ctrl-c' or 'q' to quit.", 2, 0);

    while (true)
    {
        const int ch = root.getkey();

        if (ch == 'q')
        {
            break;
        }
    }

    return 0;
}
