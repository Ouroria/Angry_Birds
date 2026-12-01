#include "pch.h"
#include "Projectile.h"

Projectile::Projectile()
{
}

void Projectile::fire(ShotSettings _settings)
{
    this->settings = _settings;

    cyclone::RigidBody& body = getBody();

    cyclone::Vector3 origin = settings.getOrigin();
    cyclone::Vector3 direction = settings.getDirection();

    cyclone::real speed = settings.getSpeed();

    body.setPosition(origin);

    body.setVelocity(
        direction.x * speed,
        direction.y * speed,
        direction.z * speed
    );
    body.setAcceleration(0.0, -9.81, 0.0);
    body.setRotation(0, 0, 0);
    body.setAwake(true);
}

void Projectile::update(cyclone::real _dt)
{
    if (_dt <= 0.0f)
        return;

    cyclone::RigidBody& body = getBody();

    body.integrate(_dt);

    sphere.calculateInternals();
}

void Projectile::draw() const
{
    const cyclone::RigidBody& body = getBody();
    const cyclone::Vector3& position = body.getPosition();

    DrawSphere(
        Vector3{
             static_cast<float>(position.x),
            static_cast<float>(position.y),
            static_cast<float>(position.z)
        },
        getCollider().radius,
        BLUE
    );
}

cyclone::CollisionSphere& Projectile::getCollider()
{
    return sphere;
}

const cyclone::CollisionSphere& Projectile::getCollider() const
{
    return sphere;
}