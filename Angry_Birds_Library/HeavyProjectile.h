#pragma once
#ifndef ANGRY_BIRDS_HEAVY_PROJECTILE_H
#define ANGRY_BIRDS_HEAVY_PROJECTILE_H

#include "Projectile.h"

class HeavyProjectile : public Projectile
{
private:
    const cyclone::real mass;
    const cyclone::real radius;
public:
    HeavyProjectile();
    ~HeavyProjectile() override = default;

    cyclone::real getMass() const { return mass; }
    cyclone::real getRadius() const { return radius; }

    void configurePhysics();
};


#endif // ANGRY_BIRDS_HEAVY_PROJECTILE_H