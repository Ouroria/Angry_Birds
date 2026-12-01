#include "pch.h"
#include "Block.h"
#include "raylib.h"

Block::~Block()
{
}

void GameEntity::Draw()
{
}

cyclone::RigidBody& Block::getBody()
{
    return m_body;
}

cyclone::CollisionBox& Block::getCollisionBox()
{
    return m_collisionBox;
}

void Block::Draw()
{
    cyclone::Vector3 position = m_body.getPosition();
    cyclone::Vector3 halfSize = m_collisionBox.halfSize;

    Vector3 raylibPosition{
        static_cast<float>(position.x),
        static_cast<float>(position.y),
        static_cast<float>(position.z)
    };

    float width = static_cast<float>(halfSize.x * 2.0);
    float height = static_cast<float>(halfSize.y * 2.0);
    float length = static_cast<float>(halfSize.z * 2.0);

    DrawCube(raylibPosition, width, height, length, BROWN);
    DrawCubeWires(raylibPosition, width, height, length, BLACK);
}