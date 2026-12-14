#include "style.h"

Color::Color(unsigned char anRed, unsigned char anGreen, unsigned char anBlue) :
    red { anRed },
    green { anGreen },
    blue { anBlue }
{
}

ColorPair::ColorPair() :
    // TODO (gh-2): Default ColorPair should be ncurses-derived default, not white & black.
    ColorPair(TERMCAPP_WHITE, TERMCAPP_BLACK)
{
}

ColorPair::ColorPair(Color acForeground, Color acBackground) :
    foreground { acForeground },
    background { acBackground }
{
}

Style::Style() :
    Style(Format::NONE, ColorPair {}, Align::LEFT)
{
}

Style::Style(ColorPair acColorPair) :
    Style(Format::NONE, acColorPair, Align::LEFT)
{
}

Style::Style(Align aeAlign) :
    Style(Format::NONE, ColorPair {}, aeAlign)
{
}

Style::Style(Format acFormat, ColorPair acPair, Align aeAlign) :
    pair { acPair },
    format { acFormat },
    align { aeAlign }
{
}
