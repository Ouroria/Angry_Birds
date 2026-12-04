
#include "pch.h"
#include <gtest/gtest.h>
#include "Launcher.h"

TEST(LauncherTests, DefaultValues)
{
    Launcher launcher;

    EXPECT_FLOAT_EQ(launcher.getYaw(), 0.0f);
    EXPECT_FLOAT_EQ(launcher.getPitch(), 5.0f);
    EXPECT_FLOAT_EQ(launcher.getSpeed(), 8.0f);
}

TEST(LauncherTests, YawCannotExceedLimits)
{
    Launcher launcher;

    launcher.setYaw(50.0f);
    EXPECT_FLOAT_EQ(launcher.getYaw(), 30.0f);

    launcher.setYaw(-50.0f);
    EXPECT_FLOAT_EQ(launcher.getYaw(), -30.0f);
}

TEST(LauncherTests, PitchCannotExceedLimits)
{
    Launcher launcher;

    launcher.setPitch(80.0f);
    EXPECT_FLOAT_EQ(launcher.getPitch(), 55.0f);

    launcher.setPitch(0.0f);
    EXPECT_FLOAT_EQ(launcher.getPitch(), 5.0f);
}

TEST(LauncherTests, SpeedCannotExceedLimits)
{
    Launcher launcher;

    launcher.setSpeed(30.0f);
    EXPECT_FLOAT_EQ(launcher.getSpeed(), 22.0f);

    launcher.setSpeed(2.0f);
    EXPECT_FLOAT_EQ(launcher.getSpeed(), 8.0f);
}

TEST(LauncherTests, BuildShotSettingsUsesCorrectProjectile)
{
    Launcher launcher;

    auto settings =
        launcher.BuildShotSettings(projectileKind::Heavy);

    EXPECT_EQ(
        settings.getProjectileKind(),
        projectileKind::Heavy
    );
}
