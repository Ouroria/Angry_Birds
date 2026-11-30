#include "pch.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "LevelBuilder.h"


TEST(PillarBlockTests, HasCorrectMass)
{
    PillarBlock pillar;

    EXPECT_FLOAT_EQ(pillar.getBody().getMass(), 3.0f);
}


TEST(PillarBlockTests, HasCorrectPosition)
{
    PillarBlock pillar;

    cyclone::Vector3 position = pillar.getBody().getPosition();

    EXPECT_FLOAT_EQ(position.x, 0.0f);
    EXPECT_FLOAT_EQ(position.y, 1.5f);
    EXPECT_FLOAT_EQ(position.z, 0.0f);
}

TEST(PillarBlockTests, HasCorrectDimensions)
{
    PillarBlock pillar;

    cyclone::Vector3 halfSize = pillar.getCollisionBox().halfSize;

    EXPECT_FLOAT_EQ(halfSize.x, 0.5f);
    EXPECT_FLOAT_EQ(halfSize.y, 1.5f);
    EXPECT_FLOAT_EQ(halfSize.z, 0.5f);
}

TEST(PillarBlockTests, HasCorrectInertia)
{
    PillarBlock pillar;

    cyclone::Matrix3 expectedInertia;
    expectedInertia.setBlockInertiaTensor(
        cyclone::Vector3(0.5f, 1.5f, 0.5f),
        3.0f
    );

    cyclone::Matrix3 actualInertia = pillar.getBody().getInertiaTensor();

    EXPECT_FLOAT_EQ(actualInertia.data[0], expectedInertia.data[0]);
    EXPECT_FLOAT_EQ(actualInertia.data[4], expectedInertia.data[4]);
    EXPECT_FLOAT_EQ(actualInertia.data[8], expectedInertia.data[8]);
}

TEST(PillarBlockTests, CollisionBoxUsesCorrectBody)
{
    PillarBlock pillar;

    EXPECT_EQ(pillar.getCollisionBox().body, &pillar.getBody());
}



TEST(CubeBlockTests, HasCorrectMass)
{
    CubeBlock cube;

    EXPECT_FLOAT_EQ(cube.getBody().getMass(), 1.5f);
}

TEST(CubeBlockTests, HasCorrectPosition)
{
    CubeBlock cube;

    cyclone::Vector3 position = cube.getBody().getPosition();

    EXPECT_FLOAT_EQ(position.x, 0.0f);
    EXPECT_FLOAT_EQ(position.y, 3.5f);
    EXPECT_FLOAT_EQ(position.z, 0.0f);
}

TEST(CubeBlockTests, HasCorrectDimensions)
{
    CubeBlock cube;

    cyclone::Vector3 halfSize = cube.getCollisionBox().halfSize;

    EXPECT_FLOAT_EQ(halfSize.x, 0.5f);
    EXPECT_FLOAT_EQ(halfSize.y, 0.5f);
    EXPECT_FLOAT_EQ(halfSize.z, 0.5f);
}

TEST(CubeBlockTests, HasCorrectInertia)
{
    CubeBlock cube;

    cyclone::Matrix3 expectedInertia;
    expectedInertia.setBlockInertiaTensor(
        cyclone::Vector3(0.5f, 0.5f, 0.5f),
        1.5f
    );

    cyclone::Matrix3 actualInertia = cube.getBody().getInertiaTensor();

    EXPECT_FLOAT_EQ(actualInertia.data[0], expectedInertia.data[0]);
    EXPECT_FLOAT_EQ(actualInertia.data[4], expectedInertia.data[4]);
    EXPECT_FLOAT_EQ(actualInertia.data[8], expectedInertia.data[8]);
}

TEST(CubeBlockTests, CollisionBoxUsesCorrectBody)
{
    CubeBlock cube;

    EXPECT_EQ(cube.getCollisionBox().body, &cube.getBody());
}


TEST(LevelBuilderTests, CreatesTwoEntities)
{
    SceneObjects sceneObjects;
    LevelBuilder levelBuilder(sceneObjects);

    levelBuilder.build();

    EXPECT_NE(sceneObjects.getEntity(EntityId{ 0, 1 }), nullptr);
    EXPECT_NE(sceneObjects.getEntity(EntityId{ 1, 1 }), nullptr);
}

TEST(LevelBuilderTests, CreatesCorrectBlockTypes)
{
    SceneObjects sceneObjects;
    LevelBuilder levelBuilder(sceneObjects);

    levelBuilder.build();

    EXPECT_NE(dynamic_cast<PillarBlock*>(
        sceneObjects.getEntity(EntityId{ 0, 1 })), nullptr);

    EXPECT_NE(dynamic_cast<CubeBlock*>(
        sceneObjects.getEntity(EntityId{ 1, 1 })), nullptr);
}