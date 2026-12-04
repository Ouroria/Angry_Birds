#pragma once
#ifndef ANGRY_BIRDS_TRAJECTORY_PREDICTOR_H
#define ANGRY_BIRDS_TRAJECTORY_PREDICTOR_H
#include "ShotSettings.h"
#include "CameraManager.h"

class TrajectoryPredictor
{
private:
	std::vector<cyclone::Vector3> m_trajectoryPoints;

public:
	void PredictUntilContact(ShotSettings _settings);
	void Draw(const Camera3D& _camera) const;
	void Clear();
	const std::vector<cyclone::Vector3>& GetTrajectoryPoints() const;
};

#endif // ANGRY_BIRDS_TRAJECTORY_PREDICTOR_H