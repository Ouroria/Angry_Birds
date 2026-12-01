#include "pch.h"
#include "ShotSettings.h"

ShotSettings::ShotSettings()
    : m_origin(0, 0, 0), m_direction(1, 0, 0), m_speed(8.0), m_current_projectile_kind(projectileKind::Standard)
{
}

cyclone::Vector3 ShotSettings::getOrigin() const
{
    return m_origin;
}

cyclone::Vector3 ShotSettings::getDirection() const
{
    return m_direction;
}

cyclone::real ShotSettings::getSpeed() const
{
    return m_speed;
}

projectileKind ShotSettings::getProjectileKind() const
{
    return m_current_projectile_kind;
}

void ShotSettings::setOrigin(cyclone::Vector3 _orgin)
{
    m_origin = _orgin;
}

void ShotSettings::setOrigin(cyclone::real _x, cyclone::real _y, cyclone::real _z)
{
    m_origin.x = _x;
    m_origin.y = _y;
    m_origin.z = _z;
}

void ShotSettings::setDirection(cyclone::Vector3 _direction)
{
    m_direction = _direction;
}

void ShotSettings::setDirection(cyclone::real _x, cyclone::real _y, cyclone::real _z)
{
    m_direction.x = _x;
    m_direction.y = _y;
    m_direction.z = _z;
}

void ShotSettings::setSpeed(cyclone::real _speed)
{
    m_speed = _speed;
}

void ShotSettings::setProjectileKind(projectileKind _projectile)
{
    switch (_projectile) 
    {
    case projectileKind::Standard:
        m_current_projectile_kind = _projectile;
        break;
    case projectileKind::Heavy:
        m_current_projectile_kind = _projectile;
        break;

    default:
        break;
    }
}
