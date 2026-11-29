#include "pch.h"
#include "Projectile.h"

Projectile::Projectile()
{
    // Initialisation du collider
}

void Projectile::update(cyclone::real _dt)
{
}

void Projectile::draw() const
{
}

cyclone::CollisionSphere& Projectile::getCollider()
{
    return collider;
}

const cyclone::CollisionSphere& Projectile::getCollider() const
{
    return collider;
}
