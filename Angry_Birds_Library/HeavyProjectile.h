#pragma once
#ifndef ANGRY_BIRDS_HEAVY_PROJECTILE_H
#define ANGRY_BIRDS_HEAVY_PROJECTILE_H

#include "Projectile.h"

class HeavyProjectile : public Projectile
{
private:
    cyclone::real mass;
    cyclone::real radius;

public:
    HeavyProjectile();
    ~HeavyProjectile() override = default;

    cyclone::real getMass() const { return mass; }
    cyclone::real getRadius() const { return radius; }
    
    void configurePhysics() override;
};


#endif // ANGRY_BIRDS_HEAVY_PROJECTILE_H