#ifndef PHYSICS_REGISTRATION_H
#define PHYSICS_REGISTRATION_H

#include "EntityId.h"
#include "body.h"
#include "collide_fine.h"

enum class ShapeKind
{
    Sphere,
    Box
};

struct PhysicsRegistration
{
    EntityId id;
    cyclone::RigidBody* bodyPtr = nullptr;
    cyclone::CollisionPrimitive* colliderPtr = nullptr;
    ShapeKind kind;
};

#endif