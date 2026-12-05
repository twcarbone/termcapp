#include <stdexcept>

#include "util.h"

namespace
{
void check_min_width(std::string_view asFunc, std::string_view asText, size_t anWidth)
{
    if (asText.size() > anWidth)
    {
        throw std::runtime_error(std::string(asFunc) + "(): str len (" + std::to_string(asText.size())
                                 + ") exceeds width (" + std::to_string(anWidth) + ")");
    }
}
}

std::string termcapp::ljust(std::string_view asText, size_t anWidth, char asFillChar)
{
    check_min_width(__func__, asText, anWidth);

    return std::string(asText) + std::string(anWidth - asText.size(), asFillChar);
}

std::string termcapp::rjust(std::string_view asText, size_t anWidth, char asFillChar)
{
    check_min_width(__func__, asText, anWidth);

    return std::string(anWidth - asText.size(), asFillChar) + std::string(asText);
}

std::string termcapp::center(std::string_view asText, size_t anWidth, char asFillChar)
{
    check_min_width(__func__, asText, anWidth);

    size_t lnTotalPad = anWidth - asText.size();
    size_t lnLeftPad = lnTotalPad / 2;  // Put extra padding on right for odd total padding.
    size_t lnRightPad = lnTotalPad - lnLeftPad;

    return std::string(lnLeftPad, asFillChar) + std::string(asText) + std::string(lnRightPad, asFillChar);
}
