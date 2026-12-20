#include "Graphic/Text.hpp"

#include <gtest/gtest.h>

namespace
{

TEST(Text, WidthOfOldFontIsTenUnitsPerCharacter)
{
    const Text text;
    EXPECT_FLOAT_EQ(text.width("abc", 1.5f), 45);
    EXPECT_FLOAT_EQ(text.width("", 1.5f), 0);
}

TEST(Text, WidthOfProportionalFontSumsTheAdvances)
{
    Text text;
    text.isProportional = true;
    text.glyphAdvance['A'] = 26.95f;
    text.glyphAdvance[' '] = 11.22f;
    // Advances are atlas pixels; a 64 px cell is 16 units
    EXPECT_NEAR(text.width("A A", 2), 2 * (26.95f + 11.22f + 26.95f) * 16 / 64, 1e-4f);
}

TEST(Text, WidthUsesCharactersAboveAscii)
{
    Text text;
    text.isProportional = true;
    text.glyphAdvance[0xE9] = 20;
    EXPECT_NEAR(text.width("\xE9", 1), 5, 1e-6f);
}

} // namespace
