#pragma once
#ifndef ANGRY_BIRDS_PROJECTILE_H
#define ANGRY_BIRDS_PROJECTILE_H

#include "cyclone.h"
#include "GameEntity.h"
#include "ShotSettings.h"

class Projectile : public GameEntity
{
private:
    cyclone::CollisionSphere collider;
    ShotSettings settings;

public:
    Projectile();
    virtual ~Projectile() = default;

    void fire(ShotSettings _settings);
    void update(cyclone::real _dt) override;
    void draw() const override;

    cyclone::CollisionSphere& getCollider();
    const cyclone::CollisionSphere& getCollider() const;
};

#endif //ANGRY_BIRDS_PROJECTILE_H