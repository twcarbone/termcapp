#ifndef TERMCAPP_COLOR_REGISTRY_H
#define TERMCAPP_COLOR_REGISTRY_H

#include <unordered_map>

#include "style.h"

struct ColorHash
{
    std::size_t operator()(const Color& c) const noexcept
    {
        const std::uint32_t packed = (static_cast<std::uint32_t>(c.red) << 16)
                                     | (static_cast<std::uint32_t>(c.green) << 8)
                                     | static_cast<std::uint32_t>(c.blue);
        return std::hash<std::uint32_t> {}(packed);
    }
};

struct ColorPairHash
{
    std::size_t operator()(const ColorPair& pair) const noexcept
    {
        const std::uint64_t packed = (static_cast<std::uint64_t>(pair.foreground.red) << 40)
                                     | (static_cast<std::uint64_t>(pair.foreground.green) << 32)
                                     | (static_cast<std::uint64_t>(pair.foreground.blue) << 24)
                                     | (static_cast<std::uint64_t>(pair.background.red) << 16)
                                     | (static_cast<std::uint64_t>(pair.background.green) << 8)
                                     | (static_cast<std::uint64_t>(pair.background.blue));

        return std::hash<std::uint64_t> {}(packed);
    }
};

class ColorRegistry
{
public:
    explicit ColorRegistry();
    ~ColorRegistry() = default;

    short get_color_pair(ColorPair pair);

private:
    short m_nNextColorId;
    short m_nNextPairId;
    std::unordered_map<Color, short, ColorHash> m_mColor;
    std::unordered_map<ColorPair, short, ColorPairHash> m_mColorPair;

    short find_or_create_color(Color color);
};

#endif  // TERMCAPP_COLOR_REGISTRY_H
