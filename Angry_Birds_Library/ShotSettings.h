#pragma once
#ifndef ANGRY_BIRDS_SHOT_SETTINGS_H
#define ANGRY_BIRDS_SHOT_SETTINGS_H

#include "cyclone.h"
enum class projectileKind
{
	Standard,
	Heavy
};
class ShotSettings
{
public:
	ShotSettings();

	cyclone::Vector3 getOrigin() const;
	cyclone::Vector3 getDirection() const;
	cyclone::real getSpeed() const;
	projectileKind getProjectileKind() const;

	void setOrigin(cyclone::Vector3 _orgin);
	void setOrigin(cyclone::real _x, cyclone::real _y, cyclone::real _z);
	void setDirection(cyclone::Vector3 _direction);
	void setDirection(cyclone::real _x, cyclone::real _y, cyclone::real _z);
	void setSpeed(cyclone::real _speed);
	void setProjectileKind(projectileKind _projectile);

private:
	cyclone::Vector3 m_origin;
	cyclone::Vector3 m_direction;
	cyclone::real m_speed;
	projectileKind m_current_projectile_kind;
};

#endif // ANGRY_BIRDS_SHOT_SETTINGS_H