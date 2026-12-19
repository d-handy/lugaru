#include "Utils/MouseMode.hpp"

#include <gtest/gtest.h>

#include <vector>

namespace
{

// Records the calls that would go to SDL
struct Recorder
{
    std::vector<bool> windowGrab;
    std::vector<bool> relativeMode;

    MouseMode mouseMode(bool grab)
    {
        return { grab, [this](bool on) { windowGrab.push_back(on); }, [this](bool on) { relativeMode.push_back(on); } };
    }
};

TEST(MouseMode, RelativeModeOnlyInGame)
{
    Recorder sdl;
    MouseMode mouse = sdl.mouseMode(true);
    mouse.setInMenu(false);
    mouse.setInMenu(true);
    EXPECT_EQ(sdl.relativeMode, (std::vector<bool>{ true, false }));
}

// Regression test for #85: Ctrl+G in a menu turned relative mode on
TEST(MouseMode, ToggleInMenuKeepsRelativeModeOff)
{
    Recorder sdl;
    MouseMode mouse = sdl.mouseMode(false);
    mouse.setInMenu(true);
    mouse.toggleGrab(false);
    EXPECT_TRUE(mouse.grabbed());
    EXPECT_EQ(sdl.windowGrab, (std::vector<bool>{ true }));
    EXPECT_EQ(sdl.relativeMode, (std::vector<bool>{ false, false }));
}

// Regression test for #85: leaving the menu grabbed the mouse again after Ctrl+G had released it
TEST(MouseMode, ReleasedGrabSurvivesMenu)
{
    Recorder sdl;
    MouseMode mouse = sdl.mouseMode(true);
    mouse.setInMenu(false);
    mouse.toggleGrab(false);
    mouse.setInMenu(true);
    mouse.setInMenu(false);
    EXPECT_FALSE(mouse.grabbed());
    EXPECT_EQ(sdl.relativeMode, (std::vector<bool>{ true, false, false, false }));
}

TEST(MouseMode, ToggleInWindowSwitchesGrab)
{
    Recorder sdl;
    MouseMode mouse = sdl.mouseMode(true);
    mouse.setInMenu(false);
    mouse.toggleGrab(false);
    mouse.toggleGrab(false);
    EXPECT_EQ(sdl.windowGrab, (std::vector<bool>{ false, true }));
    EXPECT_EQ(sdl.relativeMode, (std::vector<bool>{ true, false, true }));
}

// In fullscreen there is nothing outside the window, so Ctrl+G grabs and never releases
TEST(MouseMode, ToggleInFullscreenGrabs)
{
    Recorder sdl;
    MouseMode mouse = sdl.mouseMode(true);
    mouse.toggleGrab(true);
    EXPECT_TRUE(mouse.grabbed());
    EXPECT_EQ(sdl.windowGrab, (std::vector<bool>{ true }));
}

} // namespace
