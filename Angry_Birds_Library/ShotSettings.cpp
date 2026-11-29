#include "pch.h"
#include "ShotSettings.h"

ShotSettings::ShotSettings()
    : origin(0, 0, 0),
    direction(1, 0, 0),
    speed(8.0),
    currentProjectileKind(projectileKind::Standard)
{
}

cyclone::Vector3 ShotSettings::getOrigin() const
{
    return origin;
}

cyclone::Vector3 ShotSettings::getDirection() const
{
    return direction;
}

cyclone::real ShotSettings::getSpeed() const
{
    return speed;
}

projectileKind ShotSettings::getProjectileKind() const
{
    return currentProjectileKind;
}

void ShotSettings::setOrigin(cyclone::Vector3 _orgin)
{
    origin = _orgin;
}

void ShotSettings::setOrigin(cyclone::real _x, cyclone::real _y, cyclone::real _z)
{
    origin.x = _x;
    origin.y = _y;
    origin.z = _z;
}

void ShotSettings::setDirection(cyclone::Vector3 _direction)
{
    direction = _direction;
}

void ShotSettings::setDirection(cyclone::real _x, cyclone::real _y, cyclone::real _z)
{
    direction.x = _x;
    direction.y = _y;
    direction.z = _z;
}

void ShotSettings::setSpeed(cyclone::real _speed)
{
    speed = _speed;
}

void ShotSettings::setProjectileKind(projectileKind _projectile)
{
    switch (_projectile) 
    {
    case projectileKind::Standard:
        currentProjectileKind = _projectile;
        break;
    case projectileKind::Heavy:
        currentProjectileKind = _projectile;
        break;

    default:
        break;
    }
}
