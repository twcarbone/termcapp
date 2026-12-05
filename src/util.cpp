#include <stdexcept>

#include "util.h"

std::string termcapp::rjust(std::string_view asText, size_t anWidth, char asFillChar)
{
    if (anWidth < asText.size())
    {
        throw std::runtime_error("rjust(): str len (" + std::to_string(asText.size()) + ") exceeds width ("
                                 + std::to_string(anWidth) + ")");
    }

    return std::string(anWidth - asText.size(), asFillChar) + std::string(asText);
}
