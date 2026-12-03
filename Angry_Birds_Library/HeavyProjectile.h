#pragma once
#ifndef ANGRY_BIRDS_HEAVY_PROJECTILE_H
#define ANGRY_BIRDS_HEAVY_PROJECTILE_H

#include "Projectile.h"

class HeavyProjectile : public Projectile
{
private:
    cyclone::real m_mass;
    cyclone::real m_radius;

public:
    HeavyProjectile();
    ~HeavyProjectile() override = default;

    cyclone::real getMass() const { return m_mass; }
    cyclone::real getRadius() const { return m_radius; }
    
    void ConfigurePhysics() override;

    bool IsProjectile() const override
    {
        return true;
    }
};


#endif // ANGRY_BIRDS_HEAVY_PROJECTILE_H