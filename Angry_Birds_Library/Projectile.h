#pragma once
#ifndef ANGRY_BIRDS_PROJECTILE_H
#define ANGRY_BIRDS_PROJECTILE_H

#include "cyclone.h"
#include "GameEntity.h"

class Projectile : public GameEntity
{
private:
    cyclone::CollisionSphere collider;

public:
    Projectile();
    virtual ~Projectile() = default;

    void update(cyclone::real dt) override;
    void draw() const override;

    cyclone::CollisionSphere& getCollider();
    const cyclone::CollisionSphere& getCollider() const;
};

#endif //ANGRY_BIRDS_PROJECTILE_H