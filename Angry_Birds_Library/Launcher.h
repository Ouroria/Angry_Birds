#pragma once
#ifndef ANGRY_BIRDS_LAUNCHER_H
#define ANGRY_BIRDS_LAUNCHER_H

#include "cyclone.h"
#include "ShotSettings.h"
#include <cmath>

class Launcher
{
private:
	cyclone::real m_yaw;
	cyclone::real m_pitch;
	cyclone::real m_speed;

public:
	Launcher();

	ShotSettings BuildShotSettings(projectileKind _kind) const;

	cyclone::real getYaw() const;
	cyclone::real getPitch() const;
	cyclone::real getSpeed() const;

	void setYaw(cyclone::real _yaw);
	void setPitch(cyclone::real _pitch);
	void setSpeed(cyclone::real _speed);

};

#endif // ANGRY_BIRDS_LAUNCHER_H