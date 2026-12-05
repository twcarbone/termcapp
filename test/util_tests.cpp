#include <gtest/gtest.h>

#include "util.h"

struct StrJustCase
{
    std::string in;
    size_t width;
    char fillchar;
    std::string out;
};

class StrJustTest : public ::testing::TestWithParam<StrJustCase>
{
};

TEST_P(StrJustTest, test_rjust)
{
    const StrJustCase& tc = GetParam();
    EXPECT_EQ(termcapp::rjust(tc.in, tc.width, tc.fillchar), tc.out);
}

std::vector<StrJustCase> RJustTestCases = {
    { "test", 6, ' ', "  test" },
    { "test", 6, '.', "..test" },
    { "test", 4, '.', "test" },
};

INSTANTIATE_TEST_SUITE_P(RJustTest,
                         StrJustTest,
                         ::testing::ValuesIn(RJustTestCases),
                         [](const ::testing::TestParamInfo<StrJustCase>& info)
                         { return "case_" + std::to_string(info.index); });
