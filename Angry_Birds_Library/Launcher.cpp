#include "pch.h"
#include "Launcher.h"

Launcher::Launcher() 
	: m_yaw(0.0), m_pitch(5.0), m_speed(8.0)
{
}

ShotSettings Launcher::BuildShotSettings(projectileKind _kind) const
{
	ShotSettings settings;

	const cyclone::real yawRad =
		m_yaw * 3.14159265f / 180.0f;

	const cyclone::real pitchRad =
		m_pitch * 3.14159265f / 180.0f;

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
	settings.setSpeed(m_speed);
	settings.setProjectileKind(_kind);

	return settings;
}

cyclone::real Launcher::getYaw() const
{
	return m_yaw;
}

cyclone::real Launcher::getPitch() const
{
	return m_pitch;
}

cyclone::real Launcher::getSpeed() const
{
	return m_speed;
}

void Launcher::setYaw(cyclone::real _yaw)
{
	if (_yaw < -30)
		_yaw = -30;
	if (_yaw > 30)
		_yaw = 30; 

	m_yaw = _yaw;
}

void Launcher::setPitch(cyclone::real _pitch)
{
	if (_pitch < 5.0)
		_pitch = 5.0;

	if (_pitch > 55.0)
		_pitch = 55.0;

	m_pitch = _pitch;
}

void Launcher::setSpeed(cyclone::real _speed)
{
	if (_speed < 8.0)
		_speed = 8.0;

	if (_speed > 22.0)
		_speed = 22.0;
	m_speed = _speed;
}