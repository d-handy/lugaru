#include "User/ScreenSize.hpp"

#include <gtest/gtest.h>

namespace
{

const std::set<Resolution> kLaptopAndMonitor{ { 1280, 800 }, { 1920, 1200 }, { 2560, 1080 }, { 1920, 1440 } };
const Resolution kFallback{ 1920, 1200 };

TEST(ValidResolution, KeepsAvailableMode)
{
    EXPECT_EQ(validResolution({ 2560, 1080 }, kLaptopAndMonitor, kFallback), Resolution(2560, 1080));
}

TEST(ValidResolution, KeepsWindowSizeThatIsNoMode)
{
    EXPECT_EQ(validResolution({ 1000, 700 }, kLaptopAndMonitor, kFallback), Resolution(1000, 700));
}

// The widest and the tallest mode may come from different displays
TEST(ValidResolution, BoundsWidthAndHeightByDifferentModes)
{
    EXPECT_EQ(validResolution({ 2560, 1440 }, kLaptopAndMonitor, kFallback), Resolution(2560, 1440));
}

TEST(ValidResolution, KeepsMinimum)
{
    EXPECT_EQ(validResolution(kMinimumResolution, kLaptopAndMonitor, kFallback), kMinimumResolution);
}

TEST(ValidResolution, ReplacesTooSmall)
{
    EXPECT_EQ(validResolution({ 639, 480 }, kLaptopAndMonitor, kFallback), kFallback);
    EXPECT_EQ(validResolution({ 640, 479 }, kLaptopAndMonitor, kFallback), kFallback);
}

TEST(ValidResolution, ReplacesTooLarge)
{
    EXPECT_EQ(validResolution({ 2561, 1080 }, kLaptopAndMonitor, kFallback), kFallback);
    EXPECT_EQ(validResolution({ 1920, 1441 }, kLaptopAndMonitor, kFallback), kFallback);
}

// Before #19, only the invalid dimension was replaced: 9000x1440 became 640x1440
TEST(ValidResolution, ReplacesBothDimensionsWhenOneIsInvalid)
{
    EXPECT_EQ(validResolution({ 9000, 1080 }, kLaptopAndMonitor, kFallback), kFallback);
}

TEST(ValidResolution, ReplacesEverythingWithoutModes)
{
    EXPECT_EQ(validResolution({ 1024, 768 }, {}, kFallback), kFallback);
}

} // namespace
