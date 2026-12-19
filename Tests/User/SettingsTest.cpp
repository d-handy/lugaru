#include "User/Settings.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>

// Only Linux takes the config folder from XDG_CONFIG_HOME
#if PLATFORM_LINUX

namespace
{

// Points XDG_CONFIG_HOME to a temporary folder, so the tests never touch the config of the user
class SettingsTest : public testing::Test
{
protected:
    void SetUp() override
    {
        std::filesystem::create_directories(configHome);
        setenv("XDG_CONFIG_HOME", configHome.c_str(), 1);
        DefaultSettings();
    }

    void TearDown() override
    {
        unsetenv("XDG_CONFIG_HOME");
        std::filesystem::remove_all(configHome);
    }

    const std::filesystem::path configHome = std::filesystem::path(testing::TempDir()) / "lugaru_settings_test";
};

TEST_F(SettingsTest, DisplayIsAutomaticByDefault)
{
    EXPECT_EQ(displaynumber, 0);
    EXPECT_EQ(newdisplaynumber, 0);
}

TEST_F(SettingsTest, SavesDisplayChosenInMenu)
{
    newdisplaynumber = 2;
    SaveSettings();
    DefaultSettings();
    ASSERT_TRUE(LoadSettings());
    EXPECT_EQ(displaynumber, 2);
    EXPECT_EQ(newdisplaynumber, 2);
}

// Configs written before the display setting existed
TEST_F(SettingsTest, ConfigWithoutDisplayIsAutomatic)
{
    std::filesystem::create_directories(configHome / "lugaru");
    std::ofstream(configHome / "lugaru" / "config.txt") << "Screenwidth:\n800\nScreenheight:\n600\n";
    ASSERT_TRUE(LoadSettings());
    EXPECT_EQ(displaynumber, 0);
}

} // namespace

#endif
