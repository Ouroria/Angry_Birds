#pragma once
#ifndef ANGRY_BIRDS_STANDARD_PROJECTILE_H
#define ANGRY_BIRDS_STANDARD_PROJECTILE_H

#include "Projectile.h"

class StandardProjectile : public Projectile
{
private:
    cyclone::real mass;
    cyclone::real radius;

public:
    StandardProjectile();
    ~StandardProjectile() override = default;

    cyclone::real getMass() const { return mass; }
    cyclone::real getRadius() const { return radius; }

    void configurePhysics()  override;
};


#endif // ANGRY_BIRDS_STANDARD_PROJECTILE_H