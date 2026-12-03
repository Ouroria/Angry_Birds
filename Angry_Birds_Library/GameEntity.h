#ifndef ANGRY_BIRD_OBJECT_GAMEENTITY_H
#define ANGRY_BIRD_OBJECT_GAMEENTITY_H

#include "cyclone.h"
#include "body.h"
#include "ShotSettings.h"

class GameEntity
{
protected:
    cyclone::RigidBody m_body;
public:
    GameEntity();

    virtual ~GameEntity() = default;

    virtual void Update(cyclone::real dt) = 0;
    virtual void Draw() = 0;
    virtual cyclone::CollisionSphere* getCollisionSphere()
    {
        return nullptr;
    }

    virtual cyclone::CollisionBox* getCollisionBox()
    {
        return nullptr;
    }

    cyclone::RigidBody& getRigidBody()
    {
        return m_body;
    }

    const cyclone::RigidBody& getRigidBody() const
    {
        return m_body;
    }
    virtual void Fire(ShotSettings settings) {}

    virtual bool IsProjectile() const
    {
        return false;
    }

    virtual bool IsDestructible() const
    {
        return false;
    }
};

#endif