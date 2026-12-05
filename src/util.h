#ifndef UTIL_H
#define UTIL_H

#include <string>

namespace termcapp
{

/**
 *  @brief
 *      Return `text` right-justified within `width`, padded on the left side with `fillchar`.
 *
 *  @throws
 *      std::runtime_error if `text` width exceeds `width`.
 */
std::string rjust(std::string_view text, size_t width, char fillchar = ' ');

}

#endif  // UTIL_H
