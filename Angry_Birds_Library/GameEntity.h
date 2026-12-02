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
    virtual void Fire(ShotSettings settings) {}
};

#endif