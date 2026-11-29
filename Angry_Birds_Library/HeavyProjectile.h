#pragma once
#ifndef ANGRY_BIRDS_HEAVY_PROJECTILE_H
#define ANGRY_BIRDS_HEAVY_PROJECTILE_H

#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
    HeavyProjectile();
    ~HeavyProjectile() override = default;
};


#endif // ANGRY_BIRDS_HEAVY_PROJECTILE_H