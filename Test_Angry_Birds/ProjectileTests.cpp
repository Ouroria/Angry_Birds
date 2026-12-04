
#include "pch.h"
#include <gtest/gtest.h>

#include "StandardProjectile.h"
#include "HeavyProjectile.h"
#include "ShotSettings.h"

TEST(StandardProjectileTests, HasCorrectMass)
{
    StandardProjectile projectile;

    EXPECT_FLOAT_EQ(projectile.getMass(), 1.0f);
}

TEST(StandardProjectileTests, HasCorrectRadius)
{
    StandardProjectile projectile;

    EXPECT_FLOAT_EQ(projectile.getRadius(), 0.28f);
}

TEST(StandardProjectileTests, HasCorrectCollisionSphere)
{
    StandardProjectile projectile;

    auto* sphere = projectile.getCollisionSphere();

    ASSERT_NE(sphere, nullptr);
    EXPECT_FLOAT_EQ(sphere->radius, 0.28f);
    EXPECT_NE(sphere->body, nullptr);
}

TEST(HeavyProjectileTests, HasCorrectMass)
{
    HeavyProjectile projectile;

    EXPECT_FLOAT_EQ(projectile.getMass(), 2.0f);
}

TEST(HeavyProjectileTests, HasCorrectRadius)
{
    HeavyProjectile projectile;

    EXPECT_FLOAT_EQ(projectile.getRadius(), 0.36f);
}

TEST(HeavyProjectileTests, HasCorrectCollisionSphere)
{
    HeavyProjectile projectile;

    auto* sphere = projectile.getCollisionSphere();

    ASSERT_NE(sphere, nullptr);
    EXPECT_FLOAT_EQ(sphere->radius, 0.36f);
    EXPECT_NE(sphere->body, nullptr);
}

TEST(ProjectileTests, FireSetsCorrectPosition)
{
    StandardProjectile projectile;

    ShotSettings settings;
    settings.setOrigin(1.0f, 5.0f, 3.0f);
    settings.setDirection(0.0f, 1.0f, 0.0f);
    settings.setSpeed(10.0f);

    projectile.Fire(settings);

    auto* body = projectile.getCollisionSphere()->body;

    ASSERT_NE(body, nullptr);

    EXPECT_FLOAT_EQ(body->getPosition().x, 1.0f);
    EXPECT_FLOAT_EQ(body->getPosition().y, 5.0f);
    EXPECT_FLOAT_EQ(body->getPosition().z, 3.0f);
}

TEST(ProjectileTests, FireSetsCorrectVelocity)
{
    StandardProjectile projectile;

    ShotSettings settings;
    settings.setOrigin(0.0f, 2.0f, 0.0f);
    settings.setDirection(1.0f, 0.0f, 0.0f);
    settings.setSpeed(10.0f);

    projectile.Fire(settings);

    auto* body = projectile.getCollisionSphere()->body;

    ASSERT_NE(body, nullptr);

    EXPECT_FLOAT_EQ(body->getVelocity().x, 10.0f);
    EXPECT_FLOAT_EQ(body->getVelocity().y, 0.0f);
    EXPECT_FLOAT_EQ(body->getVelocity().z, 0.0f);
}

TEST(ProjectileTests, UpdateMovesProjectile)
{
    StandardProjectile projectile;

    ShotSettings settings;
    settings.setOrigin(0.0f, 10.0f, 0.0f);
    settings.setDirection(1.0f, 0.0f, 0.0f);
    settings.setSpeed(10.0f);

    projectile.Fire(settings);

    auto* body = projectile.getCollisionSphere()->body;

    const float initialX = body->getPosition().x;

    projectile.Update(0.1f);

    EXPECT_GT(body->getPosition().x, initialX);
}

TEST(ProjectileTests, UpdateIgnoresNegativeDeltaTime)
{
    StandardProjectile projectile;

    ShotSettings settings;
    settings.setOrigin(0.0f, 10.0f, 0.0f);
    settings.setDirection(1.0f, 0.0f, 0.0f);
    settings.setSpeed(10.0f);

    projectile.Fire(settings);

    auto* body = projectile.getCollisionSphere()->body;

    const auto initialPosition = body->getPosition();

    projectile.Update(-0.1f);

    EXPECT_FLOAT_EQ(body->getPosition().x, initialPosition.x);
    EXPECT_FLOAT_EQ(body->getPosition().y, initialPosition.y);
    EXPECT_FLOAT_EQ(body->getPosition().z, initialPosition.z);
}
