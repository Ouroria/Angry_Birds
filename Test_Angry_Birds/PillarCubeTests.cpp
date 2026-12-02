#include "pch.h"
#include "PillarBlock.h"
#include "CubeBlock.h"
#include "LevelBuilder.h"


TEST(LevelBuilderTests, CreatesTwoEntities)
{
    PhysicsWorld physicsWorld;
    SceneObjects sceneObjects(physicsWorld);
    LevelBuilder levelBuilder(sceneObjects);

    levelBuilder.Build();

    EXPECT_NE(sceneObjects.getEntity(EntityId{ 0, 1 }), nullptr);
    EXPECT_NE(sceneObjects.getEntity(EntityId{ 1, 1 }), nullptr);
}

TEST(LevelBuilderTests, CreatesCorrectBlockTypes)
{
    PhysicsWorld physicsWorld;
    SceneObjects sceneObjects(physicsWorld);
    LevelBuilder levelBuilder(sceneObjects);

    levelBuilder.Build();

    EXPECT_NE(dynamic_cast<PillarBlock*>(
        sceneObjects.getEntity(EntityId{ 0, 1 })), nullptr);

    EXPECT_NE(dynamic_cast<CubeBlock*>(
        sceneObjects.getEntity(EntityId{ 1, 1 })), nullptr);
}