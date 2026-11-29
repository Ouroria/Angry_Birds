#ifndef ANGRY_BIRD_OBJECT_GAMEENTITY_H
#define ANGRY_BIRD_OBJECT_GAMEENTITY_H

#include "cyclone.h"
#include "body.h"

class GameEntity
{
private:
    cyclone::RigidBody body;
public:
    GameEntity();

    virtual ~GameEntity() = default;

    virtual void update(cyclone::real dt) = 0;
    virtual void draw() const = 0;

    cyclone::RigidBody& getBody()
    {
        return body;
    }

    const cyclone::RigidBody& getBody() const
    {
        return body;
    }
};

#endif