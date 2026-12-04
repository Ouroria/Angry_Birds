#include "pch.h"
#include "TrajectoryPredictor.h"

void TrajectoryPredictor::PredictUntilContact(ShotSettings _settings)
{
    m_trajectoryPoints.clear();

    cyclone::Vector3 position = _settings.getOrigin();
    cyclone::Vector3 direction = _settings.getDirection();

    cyclone::real speed = _settings.getSpeed();

    cyclone::Vector3 velocity = direction * speed;
    cyclone::Vector3 acceleration(0.0, -9.81, 0.0);

    constexpr cyclone::real dt = 0.05f;
    constexpr int maxSteps = 200;

    for (int i = 0; i < maxSteps; ++i)
    {
        m_trajectoryPoints.push_back(position);

        velocity += acceleration * dt;
        position += velocity * dt;

        if (position.y <= 0.0f)
            break;
    }
}

void TrajectoryPredictor::Draw(const Camera3D& _camera) const
{
    for (const auto& point : m_trajectoryPoints)
    {
        DrawSphere(
            Vector3{
            static_cast<float>(point.x),
            static_cast<float>(point.y),
            static_cast<float>(point.z)
            },
            0.08f,
            GREEN
        );
    }
}

void TrajectoryPredictor::Clear()
{
    m_trajectoryPoints.clear();
}

const std::vector<cyclone::Vector3>& TrajectoryPredictor::GetTrajectoryPoints() const
{
    return m_trajectoryPoints;
}