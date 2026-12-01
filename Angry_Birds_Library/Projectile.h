#pragma once
#ifndef ANGRY_BIRDS_PROJECTILE_H
#define ANGRY_BIRDS_PROJECTILE_H

#include "cyclone.h"
#include "GameEntity.h"
#include "ShotSettings.h"
#include "raylib.h"

class Projectile : public GameEntity
{
protected:
    cyclone::CollisionSphere sphere;
    ShotSettings settings;

    virtual void configurePhysics() = 0;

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