#include "pch.h"
#include "StandardProjectile.h"

StandardProjectile::StandardProjectile() : m_mass(1.0), m_radius(0.28)
{
    ConfigurePhysics();
}

void StandardProjectile::ConfigurePhysics()
{

    const cyclone::real inertia =
        0.4f * m_mass * m_radius * m_radius;

    cyclone::Matrix3 inertiaTensor;

    inertiaTensor.setInertiaTensorCoeffs(
        inertia, inertia, inertia
    );

    m_body.setInertiaTensor(inertiaTensor);
    m_body.setMass(m_mass);
    m_body.setAcceleration(0.0f, -9.81f, 0.0f);

    m_body.setLinearDamping(0.99f);
    m_body.setAngularDamping(0.99f);

    m_sphere.body = &m_body;
    m_sphere.radius = m_radius;
    m_sphere.offset = cyclone::Matrix4();

    m_body.setCanSleep(false);
    m_body.setAwake(true);
}