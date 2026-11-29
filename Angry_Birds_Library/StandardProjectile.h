#pragma once
#ifndef ANGRY_BIRDS_STANDARD_PROJECTILE_H
#define ANGRY_BIRDS_STANDARD_PROJECTILE_H

#include "Projectile.h"

class StandardProjectile : public Projectile
{
public:
    StandardProjectile();
    ~StandardProjectile() override = default;
};


#endif // ANGRY_BIRDS_STANDARD_PROJECTILE_H