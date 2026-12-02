#ifndef PHYSICS_WORLD_H
#define PHYSICS_WORLD_H

#include <vector>

#include "PhysicsRegistration.h"
#include "contacts.h"
#include "collide_fine.h"

class PhysicsWorld
{
public:
    PhysicsWorld();

    bool RegisterSphere(
        EntityId id,
        cyclone::RigidBody& body,
        cyclone::CollisionSphere& sphere
    );

    bool RegisterBox(
        EntityId id,
        cyclone::RigidBody& body,
        cyclone::CollisionBox& box
    );

    void RegisterPlane(const cyclone::CollisionPlane& plane);
    bool UnregisterObject(EntityId id);

    void Step(cyclone::real dt);
    void Reset();
    bool IsPairCoverageComplete() const;

private:
    std::vector<PhysicsRegistration> m_registrations;
    std::vector<cyclone::CollisionPlane> m_planes;
    std::vector<cyclone::Contact> m_contactBuffer;
    cyclone::CollisionData m_collisionData;
    cyclone::ContactResolver m_resolver;
    void DetectSphereSphere();
    void IntegrateBodies(cyclone::real dt);
    void UpdateColliders();
    void ResolveCollisions(cyclone::real dt);
    void DetectBoxSphere();
    void DetectBoxBox();
    void DetectSpherePlane();
    void DetectBoxPlane();
    bool IsFixedPair(
        const PhysicsRegistration& first,
        const PhysicsRegistration& second
    ) const;
    bool m_pairCoverageComplete = true;

    void DetectSphereSpherePair(
        PhysicsRegistration& a,
        PhysicsRegistration& b
    );

    void DetectBoxSpherePair(
        PhysicsRegistration& a,
        PhysicsRegistration& b
    );

    void DetectBoxBoxPair(
        PhysicsRegistration& a,
        PhysicsRegistration& b
    );

    void DetectSpherePlaneFor(
        PhysicsRegistration& registration
    );

    void DetectBoxPlaneFor(
        PhysicsRegistration& registration
    );

    bool HasContactSpace();
};

#endif