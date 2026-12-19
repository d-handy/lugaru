#include "Utils/Input.hpp"

#include <gtest/gtest.h>

namespace
{

TEST(RelativeMouseMode, OnlyInGameWithMouseGrab)
{
    EXPECT_TRUE(Input::relativeMouseMode(false, true));
}

// In menus the drawn cursor follows the system pointer and its acceleration
TEST(RelativeMouseMode, OffInMenus)
{
    EXPECT_FALSE(Input::relativeMouseMode(true, true));
    EXPECT_FALSE(Input::relativeMouseMode(true, false));
}

TEST(RelativeMouseMode, OffWithoutMouseGrab)
{
    EXPECT_FALSE(Input::relativeMouseMode(false, false));
}

} // namespace
