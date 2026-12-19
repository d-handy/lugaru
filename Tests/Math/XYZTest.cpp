#include "Math/XYZ.hpp"

#include <gtest/gtest.h>

namespace
{

// float arithmetic and the 2*pi approximation in DoRotation stay well below this
constexpr float kTolerance = 1e-5f;

XYZ makeXYZ(float x, float y, float z)
{
    XYZ v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

void expectNear(const XYZ& actual, const XYZ& expected)
{
    EXPECT_NEAR(actual.x, expected.x, kTolerance);
    EXPECT_NEAR(actual.y, expected.y, kTolerance);
    EXPECT_NEAR(actual.z, expected.z, kTolerance);
}

TEST(XYZ, NormaliseScalesToUnitLength)
{
    XYZ v = makeXYZ(3, 4, 0);
    Normalise(&v);
    expectNear(v, makeXYZ(0.6f, 0.8f, 0));
}

TEST(XYZ, NormaliseLeavesZeroVectorUnchanged)
{
    XYZ v = makeXYZ(0, 0, 0);
    Normalise(&v);
    expectNear(v, makeXYZ(0, 0, 0));
}

TEST(XYZ, CrossProductOfAxesIsRightHanded)
{
    XYZ result;
    CrossProduct(makeXYZ(1, 0, 0), makeXYZ(0, 1, 0), &result);
    expectNear(result, makeXYZ(0, 0, 1));

    CrossProduct(makeXYZ(0, 1, 0), makeXYZ(1, 0, 0), &result);
    expectNear(result, makeXYZ(0, 0, -1));
}

TEST(XYZ, CrossProductOfGeneralVectors)
{
    XYZ result;
    CrossProduct(makeXYZ(1, 2, 3), makeXYZ(4, 5, 6), &result);
    expectNear(result, makeXYZ(-3, 6, -3));
}

TEST(XYZ, DotProduct)
{
    const XYZ a = makeXYZ(1, 2, 3);
    const XYZ b = makeXYZ(4, -5, 6);
    EXPECT_NEAR(dotproduct(&a, &b), 12, kTolerance);
}

TEST(XYZ, FindDistance)
{
    // Differences 3, 4, 12 in all three axes: 3^2 + 4^2 + 12^2 = 13^2
    XYZ a = makeXYZ(1, 2, 3);
    XYZ b = makeXYZ(4, 6, 15);
    EXPECT_NEAR(findDistance(&a, &b), 13, kTolerance);
}

// DoRotation takes degrees
TEST(XYZ, DoRotationAboutEachAxis)
{
    expectNear(DoRotation(makeXYZ(0, 1, 0), 90, 0, 0), makeXYZ(0, 0, 1));
    expectNear(DoRotation(makeXYZ(1, 0, 0), 0, 90, 0), makeXYZ(0, 0, -1));
    expectNear(DoRotation(makeXYZ(1, 0, 0), 0, 0, 90), makeXYZ(0, 1, 0));
}

// Rotations do not commute: DoRotation turns about y first, then z, then x.
// Turning about x first would leave (1, 0, 0) on the x axis and give (0, 0, -1).
TEST(XYZ, DoRotationTurnsAboutYBeforeX)
{
    expectNear(DoRotation(makeXYZ(1, 0, 0), 90, 90, 0), makeXYZ(0, 1, 0));
}

} // namespace
