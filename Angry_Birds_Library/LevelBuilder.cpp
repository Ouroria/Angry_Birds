#include "pch.h"
#include "LevelBuilder.h"
#include "PillarBlock.h"
#include "CubeBlock.h"

LevelBuilder::LevelBuilder(SceneObjects& _sceneObjects)
    : m_sceneObjects(_sceneObjects)
{
}

LevelBuilder::~LevelBuilder()
{
}

void LevelBuilder::Build()
{
    m_sceneObjects.createEntity<PillarBlock>();
    m_sceneObjects.createEntity<CubeBlock>();
}