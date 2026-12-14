#include <ncurses.h>

#include <iostream>

#include "color_registry.h"

ColorRegistry::ColorRegistry() :
    m_nNextColorId { 8 },
    m_nNextPairId { 1 },
    m_mColor {
        // clang-format off
        { TERMCAPP_BLACK , COLOR_BLACK },
        { TERMCAPP_RED , COLOR_RED },
        { TERMCAPP_GREEN , COLOR_GREEN },
        { TERMCAPP_YELLOW , COLOR_YELLOW },
        { TERMCAPP_BLUE , COLOR_BLUE },
        { TERMCAPP_MAGENTA , COLOR_MAGENTA },
        { TERMCAPP_CYAN , COLOR_CYAN },
        { TERMCAPP_WHITE , COLOR_WHITE },
        // clang-format on
    }
{
}

short ColorRegistry::get_color_pair(ColorPair acPair)
{
    auto it = m_mColorPair.find(acPair);

    if (it != m_mColorPair.end())
    {
        return it->second;
    }

    const short pair_id = m_nNextPairId++;

    if (pair_id >= COLOR_PAIRS)
    {
        throw std::runtime_error(std::string { __PRETTY_FUNCTION__ }
                                 + ": attempt to create color pair that exceeds COLOR_PAIRS");
    }

    const short foreground_id = find_or_create_color(acPair.foreground);
    const short background_id = find_or_create_color(acPair.background);

    init_pair(pair_id, foreground_id, background_id);

    m_mColorPair.emplace(acPair, pair_id);
    return pair_id;
}

short ColorRegistry::find_or_create_color(Color acColor)
{
    auto it = m_mColor.find(acColor);

    if (it != m_mColor.end())
    {
        return it->second;
    }

    const short id = m_nNextColorId++;

    if (id >= COLORS)
    {
        throw std::runtime_error(std::string { __PRETTY_FUNCTION__ }
                                 + ": attempt to create color that exceeds COLORS");
    }

    const short r_intensity = (acColor.red * 1000) / 255;
    const short g_intensity = (acColor.green * 1000) / 255;
    const short b_intensity = (acColor.blue * 1000) / 255;

    // TODO (gh-3): Select the nearest color if the color can't be created.

    init_color(id, r_intensity, g_intensity, b_intensity);

    m_mColor.emplace(acColor, id);
    return id;
}
