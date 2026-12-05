#include <gtest/gtest.h>

#include "util.h"

using namespace termcapp;

// clang-format off

#define EXPECT_THROW_MSG(stmt, etype, msg)                                              \
    try                                                                                 \
    {                                                                                   \
        stmt;                                                                           \
        ADD_FAILURE() << "Expected exception " #etype;                                  \
    }                                                                                   \
    catch (const etype& ex)                                                             \
    {                                                                                   \
        EXPECT_EQ(std::string(ex.what()), std::string(msg));                            \
    }                                                                                   \
    catch (...)                                                                         \
    {                                                                                   \
        ADD_FAILURE() << "Expected exception " #etype " but caught something else";     \
    }

// clang-format on

TEST(UtilTest, test_ljust)
{
    EXPECT_EQ(ljust("test", 6), "test  ");
    EXPECT_EQ(ljust("test", 6, '.'), "test..");
    EXPECT_EQ(ljust("test", 4, '.'), "test");
}

TEST(UtilTest, test_rjust)
{
    EXPECT_EQ(rjust("test", 6), "  test");
    EXPECT_EQ(rjust("test", 6, '.'), "..test");
    EXPECT_EQ(rjust("test", 4, '.'), "test");
}

TEST(UtilTest, test_center)
{
    EXPECT_EQ(center("test", 5), "test ");
    EXPECT_EQ(center("test", 6), " test ");
    EXPECT_EQ(center("test", 7), " test  ");
    EXPECT_EQ(center("test", 8, '.'), "..test..");
}

TEST(UtilTest, test_bad_justify)
{
    EXPECT_THROW_MSG(ljust("long", 3), std::runtime_error, "ljust(): str len (4) exceeds width (3)");
    EXPECT_THROW_MSG(rjust("long", 3), std::runtime_error, "rjust(): str len (4) exceeds width (3)");
    EXPECT_THROW_MSG(center("long", 3), std::runtime_error, "center(): str len (4) exceeds width (3)");
}
