#include "pch.h"
#include "Launcher.h"

Launcher::Launcher() 
	: yaw(0.0), pitch(5.0), speed(8.0)
{
}

ShotSettings Launcher::buildShotSettings(projectileKind _kind) const
{
	ShotSettings settings;

	const cyclone::real yawRad =
		yaw * 3.14159265f / 180.0f;

	const cyclone::real pitchRad =
		pitch * 3.14159265f / 180.0f;

	// Calculate direction from yaw and pitch
	cyclone::Vector3 direction(
		std::sin(yawRad) * std::cos(pitchRad),
		std::sin(pitchRad),
		std::cos(yawRad) * std::cos(pitchRad)
	);

	direction.normalise();

	// Populate ShotSettings
	settings.setOrigin(0.0, 2.0, -8.0);
	settings.setDirection(direction);
	settings.setSpeed(speed);
	settings.setProjectileKind(_kind);

	return settings;
}

cyclone::real Launcher::getYaw() const
{
	return yaw;
}

cyclone::real Launcher::getPitch() const
{
	return pitch;
}

cyclone::real Launcher::getSpeed() const
{
	return speed;
}

void Launcher::setYaw(cyclone::real _yaw)
{
	if (_yaw < -30)
		_yaw = -30;
	if (_yaw > 30)
		_yaw = 30; 

	yaw = _yaw;
}

void Launcher::setPitch(cyclone::real _pitch)
{
	if (_pitch < 5.0)
		_pitch = 5.0;

	if (_pitch > 55.0)
		_pitch = 55.0;

	pitch = _pitch;
}

void Launcher::setSpeed(cyclone::real _speed)
{
	if (_speed < 8.0)
		_speed = 8.0;

	if (_speed > 22.0)
		_speed = 22.0;
	speed = _speed;
}