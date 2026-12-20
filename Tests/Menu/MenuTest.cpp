#include "Menu/Menu.hpp"

#include <gtest/gtest.h>

namespace
{

TEST(Menu, TextSizeFromSpec)
{
    // 32 spec px are 14.22 grid units; the atlas em is 11.5 units at size 1
    EXPECT_NEAR(Menu::textSizeFromSpec(32), 1.23671f, 1e-4f);
    EXPECT_NEAR(Menu::textSizeFromSpec(40), 1.54589f, 1e-4f);
}

// Regression test: setText ignored an explicit width and height
TEST(Menu, SetTextKeepsExplicitSize)
{
    Menu::clearMenu();
    Menu::addButton(1, "ab", 0, 0);
    Menu::setText(1, "ab", 0, 0, 200, 50);
    EXPECT_EQ(Menu::getSelected(150, 40), 1);
    Menu::clearMenu();
}

TEST(Menu, SetTextMeasuresWithoutExplicitSize)
{
    Menu::clearMenu();
    Menu::addButton(1, "ab", 0, 0);
    Menu::setText(1, "abcdef", 0, 0, -1, -1);
    EXPECT_EQ(Menu::getSelected(55, 10), 1);
    EXPECT_EQ(Menu::getSelected(65, 10), -1);
    Menu::clearMenu();
}

TEST(Menu, ItemAndItsHintAreOneTarget)
{
    Menu::clearMenu();
    Menu::addItem(0, "Easier", 144, 310, 40, "Game speed 80 %");
    const int x = Menu::fromSpec(144) + 5;
    // Middle of the capitals: 310 + 14 spec px from the top
    const int y = static_cast<int>(Menu::gridHeight - Menu::fromSpec(324));
    EXPECT_EQ(Menu::getSelected(x, y), 0);
    // The hint, 24 px below the baseline of the item, also where it is wider than the item
    const int hintY = static_cast<int>(Menu::gridHeight - Menu::fromSpec(375));
    EXPECT_EQ(Menu::getSelected(x, hintY), 0);
    EXPECT_EQ(Menu::getSelected(Menu::fromSpec(144) + 100, hintY), 0);
    // Well below the hint
    const int belowY = static_cast<int>(Menu::gridHeight - Menu::fromSpec(420));
    EXPECT_EQ(Menu::getSelected(x, belowY), -1);
    Menu::clearMenu();
}

// Regression test for #104: Escape from the player menu without a player opened the campaign menu, which crashed
TEST(Menu, EscapeFromPlayersWithoutPlayerGoesToMainMenu)
{
    EXPECT_EQ(Menu::escapeTarget(7, false, false), 1);
}

TEST(Menu, EscapeTargets)
{
    EXPECT_EQ(Menu::escapeTarget(7, false, true), 5);
    for (int menu : { 3, 5 }) {
        EXPECT_EQ(Menu::escapeTarget(menu, false, true), 1) << menu;
        EXPECT_EQ(Menu::escapeTarget(menu, true, true), 2) << menu;
    }
    for (int menu : { 4, 18 }) {
        EXPECT_EQ(Menu::escapeTarget(menu, false, true), 3) << menu;
    }
    for (int menu : { 6, 9, 10 }) {
        EXPECT_EQ(Menu::escapeTarget(menu, false, true), 5) << menu;
    }
    // The difficulty menu has no Escape; Tick does not call escapeTarget for it
    EXPECT_EQ(Menu::escapeTarget(8, false, true), 8);
}

} // namespace
