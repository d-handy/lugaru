#include "Graphic/Decal.hpp"

#include <gtest/gtest.h>

#include <vector>

namespace
{

Decal make(decal_type type, float alivetime = 0)
{
    Decal decal;
    decal.type = type;
    decal.alivetime = alivetime;
    return decal;
}

std::vector<decal_type> types(const std::vector<Decal>& decals)
{
    std::vector<decal_type> result;
    result.reserve(decals.size());
    for (const Decal& decal : decals) {
        result.push_back(decal.type);
    }
    return result;
}

// Regression test for #99: removing the last decal read past the end of the vector
TEST(Decal, ModelRemovesShadowAtTheEnd)
{
    std::vector<Decal> decals{ make(blooddecal), make(shadowdecal) };
    ageModelDecals(decals, 0.1f);
    EXPECT_EQ(types(decals), (std::vector<decal_type>{ blooddecal }));
}

TEST(Decal, TerrainRemovesShadowAtTheEnd)
{
    std::vector<Decal> decals{ make(blooddecal), make(shadowdecal) };
    ageTerrainDecals(decals, 0.1f);
    EXPECT_EQ(types(decals), (std::vector<decal_type>{ blooddecal }));
}

TEST(Decal, RemovesNeighbouringExpiredDecals)
{
    std::vector<Decal> decals{ make(shadowdecal), make(shadowdecal), make(blooddecal, 59.95f), make(shadowdecal) };
    ageModelDecals(decals, 0.1f);
    EXPECT_TRUE(decals.empty());
}

TEST(Decal, AgesBloodByItsSpeed)
{
    std::vector<Decal> decals{ make(blooddecal), make(blooddecalslow), make(blooddecalfast) };
    ageModelDecals(decals, 0.3f);
    ASSERT_EQ(decals.size(), 3u);
    EXPECT_NEAR(decals[0].alivetime, 0.3f, 1e-6f);
    EXPECT_NEAR(decals[1].alivetime, 0.1f, 1e-6f);
    EXPECT_NEAR(decals[2].alivetime, 1.5f, 1e-6f);
}

TEST(Decal, BloodExpiresAtSixty)
{
    std::vector<Decal> decals{ make(blooddecal, 59.8f), make(blooddecal, 59.95f) };
    ageModelDecals(decals, 0.1f);
    ASSERT_EQ(decals.size(), 1u);
    EXPECT_NEAR(decals[0].alivetime, 59.9f, 1e-4f);
}

TEST(Decal, PrintsExpireAtFiveOnTheTerrainOnly)
{
    std::vector<Decal> terrain{ make(footprintdecal, 4.95f), make(bodyprintdecal, 4.95f), make(footprintdecal, 4.8f) };
    ageTerrainDecals(terrain, 0.1f);
    EXPECT_EQ(types(terrain), (std::vector<decal_type>{ footprintdecal }));

    std::vector<Decal> model{ make(footprintdecal, 4.95f) };
    ageModelDecals(model, 0.1f);
    EXPECT_EQ(model.size(), 1u);
}

TEST(Decal, KeepsPermanentShadowAndBreak)
{
    std::vector<Decal> decals{ make(shadowdecalpermanent, 100), make(breakdecal, 100) };
    ageTerrainDecals(decals, 0.1f);
    EXPECT_EQ(decals.size(), 2u);
    ageModelDecals(decals, 0.1f);
    EXPECT_EQ(decals.size(), 2u);
}

} // namespace
