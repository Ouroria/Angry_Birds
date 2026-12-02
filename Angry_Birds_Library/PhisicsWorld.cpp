
#include "pch.h"
#include "PhisicsWorld.h"

PhysicsWorld::PhysicsWorld()
    : m_contactBuffer(256), m_resolver(0)
{
    m_collisionData.contactArray = m_contactBuffer.data();
    m_collisionData.reset(256);
    m_resolver.setIterations(10, 10);
}

bool PhysicsWorld::RegisterSphere(
    EntityId id,
    cyclone::RigidBody& body,
    cyclone::CollisionSphere& sphere)
{
    if (sphere.body != &body)
        return false;

    PhysicsRegistration registration;
    registration.id = id;
    registration.bodyPtr = &body;
    registration.colliderPtr = &sphere;
    registration.kind = ShapeKind::Sphere;

    m_registrations.push_back(registration);
    return true;
}

bool PhysicsWorld::RegisterBox(
    EntityId id,
    cyclone::RigidBody& body,
    cyclone::CollisionBox& box)
{
    if (box.body != &body)
        return false;

    PhysicsRegistration registration;
    registration.id = id;
    registration.bodyPtr = &body;
    registration.colliderPtr = &box;
    registration.kind = ShapeKind::Box;

    m_registrations.push_back(registration);
    return true;
}

bool PhysicsWorld::UnregisterObject(EntityId id)
{
    for (auto it = m_registrations.begin();
        it != m_registrations.end(); ++it)
    {
        if (it->id == id)
        {
            m_registrations.erase(it);
            return true;
        }
    }
    return false;
}

void PhysicsWorld::RegisterPlane(
    const cyclone::CollisionPlane& plane)
{
    m_planes.push_back(plane);
}

void PhysicsWorld::Reset()
{
    m_registrations.clear();
    m_planes.clear();
    m_pairCoverageComplete = true;
}

void PhysicsWorld::Step(cyclone::real dt)
{
    IntegrateBodies(dt);
    UpdateColliders();
    ResolveCollisions(dt);
}

void PhysicsWorld::IntegrateBodies(cyclone::real dt)
{
    for (auto& registration : m_registrations)
    {
        cyclone::RigidBody* body = registration.bodyPtr;

        if (body == nullptr || body->getInverseMass() <= 0)
            continue;

        body->integrate(dt);
    }
}

void PhysicsWorld::UpdateColliders()
{
    for (auto& registration : m_registrations)
    {
        if (registration.colliderPtr == nullptr)
            continue;

        registration.colliderPtr->calculateInternals();
    }
}

void PhysicsWorld::ResolveCollisions(cyclone::real dt)
{
    m_collisionData.reset(256);
    m_pairCoverageComplete = true;

    DetectSphereSphere();
    DetectBoxSphere();
    DetectBoxBox();
    DetectSpherePlane();
    DetectBoxPlane();

    if (m_collisionData.contactCount == 0)
        return;

    m_resolver.resolveContacts(
        m_collisionData.contactArray,
        m_collisionData.contactCount,
        dt
    );

    UpdateColliders();
}

bool PhysicsWorld::HasContactSpace()
{
    if (m_collisionData.hasMoreContacts())
        return true;

    m_pairCoverageComplete = false;
    return false;
}

void PhysicsWorld::DetectSphereSphere()
{
    for (size_t i = 0; i < m_registrations.size(); ++i)
    {
        for (size_t j = i + 1; j < m_registrations.size(); ++j)
        {
            DetectSphereSpherePair(
                m_registrations[i], m_registrations[j]);
        }
    }
}

void PhysicsWorld::DetectSphereSpherePair(
    PhysicsRegistration& a,
    PhysicsRegistration& b)
{
    if (a.kind != ShapeKind::Sphere ||
        b.kind != ShapeKind::Sphere || IsFixedPair(a, b))
        return;

    if (!HasContactSpace())
        return;

    auto& s1 = *static_cast<cyclone::CollisionSphere*>(
        a.colliderPtr);
    auto& s2 = *static_cast<cyclone::CollisionSphere*>(
        b.colliderPtr);

    cyclone::CollisionDetector::sphereAndSphere(
        s1, s2, &m_collisionData);
}

void PhysicsWorld::DetectBoxSphere()
{
    for (size_t i = 0; i < m_registrations.size(); ++i)
    {
        for (size_t j = i + 1; j < m_registrations.size(); ++j)
        {
            DetectBoxSpherePair(
                m_registrations[i], m_registrations[j]);
        }
    }
}

void PhysicsWorld::DetectBoxSpherePair(
    PhysicsRegistration& a,
    PhysicsRegistration& b)
{
    bool validTypes =
        (a.kind == ShapeKind::Box && b.kind == ShapeKind::Sphere) ||
        (a.kind == ShapeKind::Sphere && b.kind == ShapeKind::Box);

    if (!validTypes || IsFixedPair(a, b))
        return;

    if (!HasContactSpace())
        return;

    auto& boxReg = a.kind == ShapeKind::Box ? a : b;
    auto& sphereReg = a.kind == ShapeKind::Sphere ? a : b;

    auto& box = *static_cast<cyclone::CollisionBox*>(
        boxReg.colliderPtr);
    auto& sphere = *static_cast<cyclone::CollisionSphere*>(
        sphereReg.colliderPtr);

    cyclone::CollisionDetector::boxAndSphere(
        box, sphere, &m_collisionData);
}

void PhysicsWorld::DetectBoxBox()
{
    for (size_t i = 0; i < m_registrations.size(); ++i)
    {
        for (size_t j = i + 1; j < m_registrations.size(); ++j)
        {
            DetectBoxBoxPair(
                m_registrations[i], m_registrations[j]);
        }
    }
}

void PhysicsWorld::DetectBoxBoxPair(PhysicsRegistration& a, PhysicsRegistration& b)
{
    if (a.kind != ShapeKind::Box || b.kind != ShapeKind::Box || IsFixedPair(a, b))
        return;

    auto& boxA = *static_cast<cyclone::CollisionBox*>(a.colliderPtr);
    auto& boxB = *static_cast<cyclone::CollisionBox*>(b.colliderPtr);

    if (!cyclone::IntersectionTests::boxAndBox(boxA, boxB))
        return;

    if (!HasContactSpace())
        return;

    cyclone::CollisionDetector::boxAndBox(boxA, boxB, &m_collisionData);
}

void PhysicsWorld::DetectSpherePlane()
{
    for (auto& registration : m_registrations)
    {
        DetectSpherePlaneFor(registration);
    }
}

void PhysicsWorld::DetectSpherePlaneFor(
    PhysicsRegistration& registration)
{
    if (registration.kind != ShapeKind::Sphere ||
        registration.bodyPtr == nullptr ||
        registration.colliderPtr == nullptr)
        return;

    if (registration.bodyPtr->getInverseMass() <= 0)
        return;

    auto& sphere = *static_cast<cyclone::CollisionSphere*>(
        registration.colliderPtr);

    for (const auto& plane : m_planes)
    {
        if (!HasContactSpace())
            return;

        cyclone::CollisionDetector::sphereAndHalfSpace(
            sphere, plane, &m_collisionData);
    }
}

void PhysicsWorld::DetectBoxPlane()
{
    for (auto& registration : m_registrations)
    {
        DetectBoxPlaneFor(registration);
    }
}

void PhysicsWorld::DetectBoxPlaneFor(
    PhysicsRegistration& registration)
{
    if (registration.kind != ShapeKind::Box ||
        registration.bodyPtr == nullptr ||
        registration.colliderPtr == nullptr)
        return;

    if (registration.bodyPtr->getInverseMass() <= 0)
        return;

    auto& box = *static_cast<cyclone::CollisionBox*>(
        registration.colliderPtr);

    for (const auto& plane : m_planes)
    {
        if (!HasContactSpace())
            return;

        cyclone::CollisionDetector::boxAndHalfSpace(
            box, plane, &m_collisionData);
    }
}

bool PhysicsWorld::IsFixedPair(
    const PhysicsRegistration& first,
    const PhysicsRegistration& second) const
{
    if (first.bodyPtr == nullptr || second.bodyPtr == nullptr)
        return true;

    return first.bodyPtr->getInverseMass() <= 0 &&
        second.bodyPtr->getInverseMass() <= 0;
}

bool PhysicsWorld::IsPairCoverageComplete() const
{
    return m_pairCoverageComplete;
}
