#ifndef TERMCAPP_STYLE
#define TERMCAPP_STYLE

#include <cstdint>

/**
 *
 *  NCURSES ATTRIBUTE BITS
 *
 *        3                   2                   1                   0
 *      1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
 *      ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ^~~~~~~~~~~~~~~
 *      attributes                      ^~~~~~~~~~~~~~~ character
 *                                      color pair
 *
 *                                ^ ^ ^
 *                                | | |
 *                                | | standout
 *                                | underline
 *                                reverse
 *
 *  NCURSES COLORS
 *
 *      using attr_t = uint32_t
 *
 *      int init_color (short color, short red, short green, short blue)
 *
 *          Create a new color.
 *
 *          Params:     `color` legal color value; default colors are not allowed.
 *                      #defined as int
 *
 *                      `red`, `green`, `blue` are 0-1000 values.
 *
 *          Returns:    OK or ERR
 *
 *      init_pair(short n, short foreground, short background)
 *
 *          Create a new color pair `n`.
 *          #defined as int
 *
 *      COLOR_PAIR(short n)
 *
 *          Return color pair `n` as an attribute. That is, bit-shifts `n` to 8-15.
 *
 *      PAIR_NUMBER(attr_t a)
 *
 *          Return color pair number from attributes `a`.
 *
 *      extern int COLORS       Number of colors that the terminal supports.
 *      extern int COLOR_PAIRS  Number of color pairs that the terminal supports.
 */

enum class Format : uint8_t
{
    NONE = 0,
    BOLD = 1 << 0,
    UNDERLINE = 1 << 1,
    REVERSE = 1 << 2,
    ITALIC = 1 << 3,
    BLINK = 1 << 4,
};

enum class Align
{
    LEFT,
    CENTER,
    RIGHT
};

struct Color
{
    Color(unsigned char red, unsigned char green, unsigned char blue);

    // FIXME: Color members should be int to allow bounds checking

    unsigned char red;
    unsigned char green;
    unsigned char blue;

    friend bool operator==(const Color& lhs, const Color& rhs) noexcept
    {
        return lhs.red == rhs.red && lhs.green == rhs.green && lhs.blue == rhs.blue;
    }
};

// FIXME: Default color?

static Color TERMCAPP_BLACK { 0, 0, 0 };
static Color TERMCAPP_RED { 255, 0, 0 };
static Color TERMCAPP_GREEN { 0, 255, 0 };
static Color TERMCAPP_YELLOW { 255, 255, 0 };
static Color TERMCAPP_BLUE { 0, 0, 255 };
static Color TERMCAPP_MAGENTA { 255, 0, 255 };
static Color TERMCAPP_CYAN { 0, 255, 255 };
static Color TERMCAPP_WHITE { 255, 255, 255 };

struct ColorPair
{
    explicit ColorPair();
    ColorPair(Color foreground, Color background);

    Color foreground;
    Color background;

    friend bool operator==(const ColorPair& lhs, const ColorPair& rhs) noexcept
    {
        return lhs.foreground == rhs.foreground && rhs.background == rhs.background;
    }
};

struct Style
{
    // You got that James Dean daydream look in your eye

    explicit Style();
    Style(Format format);
    Style(ColorPair pair);
    Style(Format format, ColorPair pair, Align align = Align::LEFT);

    ColorPair pair;
    Format format;
    Align align;
};

#endif  // TERMCAPP_STYLE
