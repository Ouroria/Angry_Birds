#include "pch.h"
#include "HeavyProjectile.h"

HeavyProjectile::HeavyProjectile() : mass(2.0), radius(0.36)
{
    configurePhysics();
}

void HeavyProjectile::configurePhysics()
{
    cyclone::RigidBody& body = getBody();
    cyclone::CollisionSphere& sphere = getCollider();

    const cyclone::real inertia =
        0.4f * mass * radius * radius;

    cyclone::Matrix3 inertiaTensor;

    inertiaTensor.setInertiaTensorCoeffs(
        inertia, inertia, inertia
    );

    body.setInertiaTensor(inertiaTensor);
    body.setMass(mass);
    body.setAcceleration(0.0f, -9.81f, 0.0f);

    body.setLinearDamping(0.99f);
    body.setAngularDamping(0.99f);

    sphere.body = &body;
    sphere.radius = radius;
    sphere.offset = cyclone::Matrix4();

    body.setCanSleep(false);
    body.setAwake(true);
}