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

TEST(ChooseDisplay, ChoosesMostPixels)
{
    // 2880x1800 has more pixels than 3840x1080, though its width plus height is smaller
    EXPECT_EQ(chooseDisplay({ { 1920, 1080 }, { 3840, 1080 }, { 2880, 1800 } }, std::nullopt), 2);
}

TEST(ChooseDisplay, ChoosesLowestIndexAmongEquals)
{
    EXPECT_EQ(chooseDisplay({ { 1280, 800 }, { 1920, 1080 }, { 1920, 1080 } }, std::nullopt), 1);
}

TEST(ChooseDisplay, KeepsRequestedEvenIfSmaller)
{
    EXPECT_EQ(chooseDisplay({ { 1280, 800 }, { 2560, 1440 } }, 0), 0);
}

TEST(ChooseDisplay, ChoosesLargestIfRequestedIsMissing)
{
    EXPECT_EQ(chooseDisplay({ { 2560, 1440 }, { 1280, 800 } }, 2), 0);
    EXPECT_EQ(chooseDisplay({ { 1280, 800 }, { 2560, 1440 } }, -1), 1);
}

TEST(ChooseDisplay, ReturnsZeroWithoutDisplays)
{
    EXPECT_EQ(chooseDisplay({}, std::nullopt), 0);
    EXPECT_EQ(chooseDisplay({}, 1), 0);
}

TEST(DisplayIndexFromNumber, CountsFromOne)
{
    EXPECT_EQ(displayIndexFromNumber("1"), 0);
    EXPECT_EQ(displayIndexFromNumber("3"), 2);
}

TEST(DisplayIndexFromNumber, RejectsNonPositiveAndNonNumbers)
{
    for (const char* number : { "0", "-1", "", "2x", " 2", "abc", "99999999999" }) {
        EXPECT_EQ(displayIndexFromNumber(number), std::nullopt) << number;
    }
}

TEST(RequestedDisplay, CommandLineBeforeConfig)
{
    EXPECT_EQ(requestedDisplay(0, 3), 0);
}

TEST(RequestedDisplay, ConfigCountsFromOne)
{
    EXPECT_EQ(requestedDisplay(std::nullopt, 1), 0);
    EXPECT_EQ(requestedDisplay(std::nullopt, 3), 2);
}

TEST(RequestedDisplay, AutomaticWithoutRequest)
{
    EXPECT_EQ(requestedDisplay(std::nullopt, 0), std::nullopt);
    EXPECT_EQ(requestedDisplay(std::nullopt, -1), std::nullopt);
}

TEST(NextDisplayNumber, CyclesThroughAutomaticAndDisplays)
{
    EXPECT_EQ(nextDisplayNumber(0, 2), 1);
    EXPECT_EQ(nextDisplayNumber(1, 2), 2);
    EXPECT_EQ(nextDisplayNumber(2, 2), 0);
}

TEST(NextDisplayNumber, StaysAutomaticWithOneOrNoDisplay)
{
    EXPECT_EQ(nextDisplayNumber(0, 1), 1);
    EXPECT_EQ(nextDisplayNumber(1, 1), 0);
    EXPECT_EQ(nextDisplayNumber(0, 0), 0);
}

// A config may name a display that is no longer connected
TEST(NextDisplayNumber, ReturnsToAutomaticFromMissingDisplay)
{
    EXPECT_EQ(nextDisplayNumber(5, 2), 0);
    EXPECT_EQ(nextDisplayNumber(-3, 2), 0);
}

} // namespace
