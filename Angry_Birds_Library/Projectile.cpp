#include "pch.h"
#include "Projectile.h"
#include <iostream>

Projectile::Projectile()
{
}

void Projectile::Fire(ShotSettings _settings)
{
    m_settings = _settings;
    cyclone::Vector3 origin = m_settings.getOrigin();
    cyclone::Vector3 direction = m_settings.getDirection();

    cyclone::real speed = m_settings.getSpeed();

    m_body.setPosition(origin);

    m_body.setVelocity(
        direction.x * speed,
        direction.y * speed,
        direction.z * speed
    );
    m_body.setAcceleration(0.0, -9.81, 0.0);
    m_body.setRotation(0, 0, 0);
    m_body.setAwake(true);
}

void Projectile::Update(cyclone::real _dt)
{
    if (_dt <= 0.0f)
        return;

    m_body.integrate(_dt);

    m_sphere.calculateInternals();
}

void Projectile::Draw() 
{
    const cyclone::Vector3& position = m_body.getPosition();

    switch (m_settings.getProjectileKind())
    {
    case(projectileKind::Standard):
        DrawSphere(
            Vector3{
                static_cast<float>(position.x),
                static_cast<float>(position.y),
                static_cast<float>(position.z)
            },
            m_sphere.radius,
            BLUE
        );
        break;
    case(projectileKind::Heavy):
        DrawSphere(
            Vector3{
                static_cast<float>(position.x),
                static_cast<float>(position.y),
                static_cast<float>(position.z)
            },
            m_sphere.radius,
            RED
        );
        break;
    }
}
