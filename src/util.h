#ifndef UTIL_H
#define UTIL_H

#include <string>

namespace termcapp
{

/**
 *  @brief
 *      Return `text` left-justified within `width`, padded on the right side with `fillchar`.
 *
 *  @throws
 *      std::runtime_error if `text.size() > width`.
 */
std::string ljust(std::string_view text, size_t width, char fillchar = ' ');

/**
 *  @brief
 *      Return `text` right-justified within `width`, padded on the left side with `fillchar`.
 *
 *  @throws
 *      std::runtime_error if `text.size() > width`.
 */
std::string rjust(std::string_view text, size_t width, char fillchar = ' ');

/**
 *  @brief
 *      Return `text` centered within `width`, padded on each side with `fillchar`. If
 *      the total padding is odd, extra padding is added to the right side.
 *
 *  @throws
 *      std::runtime_error if `text.size() > width`.
 */
std::string center(std::string_view text, size_t width, char fillchar = ' ');

}

#endif  // UTIL_H
