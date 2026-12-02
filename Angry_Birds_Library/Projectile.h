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
    ShotSettings m_settings;
    cyclone::CollisionSphere m_sphere;

    virtual void ConfigurePhysics() = 0;

public:
    Projectile();
    virtual ~Projectile() = default;

    void Fire(ShotSettings _settings);
    void Update(cyclone::real _dt) override;
    void Draw() override;
    cyclone::CollisionSphere* getCollisionSphere() override
    {
        return &m_sphere;
    }
};

#endif //ANGRY_BIRDS_PROJECTILE_H