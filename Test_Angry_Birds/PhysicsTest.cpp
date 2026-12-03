#include "pch.h"
#include "gtest/gtest.h"
#include "../Angry_Birds_Library/PhisicsWorld.h"
#include "../Angry_Birds_Library/PillarBlock.h"
#include "../Angry_Birds_Library/SceneObject.h"

TEST(PhysicsTest, RegisterSphere)
{
    PhysicsWorld world;

    EntityId id{ 0, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;

    sphere.body = &body;

    EXPECT_TRUE(world.RegisterSphere(id, body, sphere));
}

TEST(PhysicsTest, RegisterBox)
{
    PhysicsWorld world;

    EntityId id{ 1, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionBox box;

    box.body = &body;

    EXPECT_TRUE(world.RegisterBox(id, body, box));
}

TEST(PhysicsTest, UnregisterObject)
{
    PhysicsWorld world;

    EntityId id{ 0, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;

    sphere.body = &body;

    ASSERT_TRUE(world.RegisterSphere(id, body, sphere));

    EXPECT_TRUE(world.UnregisterObject(id));
    EXPECT_FALSE(world.UnregisterObject(id));
}

TEST(PhysicsTest, RegisterPlane)
{
    PhysicsWorld world;

    cyclone::CollisionPlane plane;

    EXPECT_NO_THROW(world.RegisterPlane(plane));
}

TEST(PhysicsTest, Reset)
{
    PhysicsWorld world;

    EntityId id{ 0, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;

    sphere.body = &body;

    ASSERT_TRUE(world.RegisterSphere(id, body, sphere));

    world.Reset();

    EXPECT_FALSE(world.UnregisterObject(id));
}

TEST(PhysicsTest, StepIntegratesDynamicBody)
{
    PhysicsWorld world;

    EntityId id{ 0, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;

    body.setMass(1.0);
    body.setVelocity(cyclone::Vector3(1, 0, 0));
    body.setAcceleration(cyclone::Vector3(0, 0, 0));
    body.setDamping(1.0, 1.0);

    sphere.body = &body;

    ASSERT_TRUE(world.RegisterSphere(id, body, sphere));

    world.Step(1.0);

    EXPECT_NEAR(body.getPosition().x, 1.0, 0.001);
}

TEST(PhysicsTest, StepUpdatesColliderTransform)
{
    PhysicsWorld world;

    EntityId id{ 0, 1 };
    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;

    body.setMass(1.0);
    body.setPosition(cyclone::Vector3(3, 0, 0));
    body.setVelocity(cyclone::Vector3(0, 0, 0));
    body.setAcceleration(cyclone::Vector3(0, 0, 0));
    body.setDamping(1.0, 1.0);

    sphere.body = &body;

    ASSERT_TRUE(world.RegisterSphere(id, body, sphere));

    world.Step(0.0);

    EXPECT_NEAR(sphere.getTransform().data[3], 3.0, 0.001);
}

TEST(PhysicsTest, StepResolvesSphereSphereCollision)
{
    PhysicsWorld world;

    EntityId id1{ 0, 1 };
    EntityId id2{ 1, 1 };

    cyclone::RigidBody body1;
    cyclone::RigidBody body2;

    cyclone::CollisionSphere sphere1;
    cyclone::CollisionSphere sphere2;

    body1.setMass(1.0);
    body1.setPosition(cyclone::Vector3(-0.5, 0, 0));
    body1.setDamping(1.0, 1.0);

    body2.setMass(1.0);
    body2.setPosition(cyclone::Vector3(0.5, 0, 0));
    body2.setDamping(1.0, 1.0);

    sphere1.body = &body1;
    sphere1.radius = 1.0;

    sphere2.body = &body2;
    sphere2.radius = 1.0;

    ASSERT_TRUE(world.RegisterSphere(id1, body1, sphere1));
    ASSERT_TRUE(world.RegisterSphere(id2, body2, sphere2));

    world.Step(0.0);

    EXPECT_GT(
        (body2.getPosition() - body1.getPosition()).magnitude(),
        1.0
    );
}

TEST(PhysicsTest, StepResolvesBoxSphereCollision)
{
    PhysicsWorld world;

    EntityId boxId{ 0, 1 };
    EntityId sphereId{ 1, 1 };

    cyclone::RigidBody boxBody;
    cyclone::RigidBody sphereBody;

    cyclone::CollisionBox box;
    cyclone::CollisionSphere sphere;

    boxBody.setMass(1.0);
    boxBody.setPosition(cyclone::Vector3(0, 0, 0));
    boxBody.setDamping(1.0, 1.0);

    sphereBody.setMass(1.0);
    sphereBody.setPosition(cyclone::Vector3(1.2, 0, 0));
    sphereBody.setDamping(1.0, 1.0);

    box.body = &boxBody;
    box.halfSize = cyclone::Vector3(1, 1, 1);

    sphere.body = &sphereBody;
    sphere.radius = 0.5;

    ASSERT_TRUE(world.RegisterBox(boxId, boxBody, box));
    ASSERT_TRUE(world.RegisterSphere(sphereId, sphereBody, sphere));

    world.Step(0.0);

    EXPECT_GT(
        (sphereBody.getPosition() - boxBody.getPosition()).magnitude(),
        1.2
    );
}

TEST(PhysicsTest, StepResolvesBoxBoxCollision)
{
    PhysicsWorld world;

    EntityId id1{ 0, 1 };
    EntityId id2{ 1, 1 };

    cyclone::RigidBody body1;
    cyclone::RigidBody body2;

    cyclone::CollisionBox box1;
    cyclone::CollisionBox box2;

    body1.setMass(1.0);
    body1.setPosition(cyclone::Vector3(-0.5, 0, 0));
    body1.setDamping(1.0, 1.0);

    body2.setMass(1.0);
    body2.setPosition(cyclone::Vector3(0.5, 0, 0));
    body2.setDamping(1.0, 1.0);

    box1.body = &body1;
    box1.halfSize = cyclone::Vector3(1, 1, 1);

    box2.body = &body2;
    box2.halfSize = cyclone::Vector3(1, 1, 1);

    ASSERT_TRUE(world.RegisterBox(id1, body1, box1));
    ASSERT_TRUE(world.RegisterBox(id2, body2, box2));

    world.Step(0.0);

    EXPECT_GT(
        (body2.getPosition() - body1.getPosition()).magnitude(),
        1.0
    );
}

TEST(PhysicsTest, StepResolvesSpherePlaneCollision)
{
    PhysicsWorld world;

    cyclone::RigidBody body;
    cyclone::CollisionSphere sphere;
    cyclone::CollisionPlane ground;

    body.setPosition(cyclone::Vector3(0, 0.4, 0));
    body.setVelocity(cyclone::Vector3(0, -5, 0));
    body.setMass(1.0);
    body.setAcceleration(cyclone::Vector3(0, 0, 0));
    body.setDamping(1.0, 1.0);

    sphere.body = &body;
    sphere.radius = 0.5;

    ground.direction = cyclone::Vector3(0, 1, 0);
    ground.offset = 0;

    world.RegisterSphere(EntityId{ 0, 1 }, body, sphere);
    world.RegisterPlane(ground);

    world.Step(0.1);

    EXPECT_GT(body.getPosition().y, 0.4);
}

TEST(PhysicsTest, StepResolvesBoxPlaneCollision)
{
    PhysicsWorld world;

    cyclone::RigidBody body;
    cyclone::CollisionBox box;
    cyclone::CollisionPlane ground;

    body.setPosition(cyclone::Vector3(0, 0.4, 0));
    body.setVelocity(cyclone::Vector3(0, -5, 0));
    body.setMass(1.0);
    body.setAcceleration(cyclone::Vector3(0, 0, 0));
    body.setDamping(1.0, 1.0);

    box.body = &body;
    box.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);

    ground.direction = cyclone::Vector3(0, 1, 0);
    ground.offset = 0;

    world.RegisterBox(EntityId{ 0, 1 }, body, box);
    world.RegisterPlane(ground);

    world.Step(0.1);

    EXPECT_GT(body.getPosition().y, 0.4);
}

TEST(PhysicsTest, ColliderTransformUpdatesAfterResolution)
{
    PhysicsWorld world;

    cyclone::RigidBody body1;
    cyclone::RigidBody body2;

    cyclone::CollisionSphere sphere1;
    cyclone::CollisionSphere sphere2;

    body1.setMass(1.0);
    body1.setPosition(cyclone::Vector3(-0.5, 0, 0));
    body1.setDamping(1.0, 1.0);

    body2.setMass(1.0);
    body2.setPosition(cyclone::Vector3(0.5, 0, 0));
    body2.setDamping(1.0, 1.0);

    sphere1.body = &body1;
    sphere1.radius = 1.0;

    sphere2.body = &body2;
    sphere2.radius = 1.0;

    world.RegisterSphere(EntityId{ 0, 1 }, body1, sphere1);
    world.RegisterSphere(EntityId{ 1, 1 }, body2, sphere2);

    world.Step(0.0);

    EXPECT_NEAR(
        sphere1.getTransform().data[3],
        body1.getPosition().x,
        0.001
    );
}

TEST(PhysicsTest, ReportsIncompletePairCoverage)
{
    PhysicsWorld world;
    std::vector<cyclone::RigidBody> bodies(24);
    std::vector<cyclone::CollisionSphere> spheres(24);

    for (int i = 0; i < 24; ++i)
    {
        bodies[i].setMass(1.0);
        bodies[i].setDamping(1.0, 1.0);
        bodies[i].setAcceleration(cyclone::Vector3(0, 0, 0));
        bodies[i].setPosition(cyclone::Vector3(i * 0.1, 0, 0));
        bodies[i].calculateDerivedData();
        spheres[i].body = &bodies[i];
        spheres[i].radius = 10.0;
        world.RegisterSphere(
            EntityId{ static_cast<unsigned long long>(i), 1 },
            bodies[i],
            spheres[i]
        );
    }

    world.Step(0.0);

    EXPECT_FALSE(world.IsPairCoverageComplete());
}

TEST(PhysicsTest, SceneObjectsRegistersCreatedBlock)
{
    PhysicsWorld physicsWorld;
    SceneObjects sceneObjects(physicsWorld);

    auto id = sceneObjects.createEntity<PillarBlock>();
    ASSERT_TRUE(id.has_value());

    auto* block = dynamic_cast<PillarBlock*>(
        sceneObjects.getEntity(*id)
        );
    ASSERT_NE(block, nullptr);

    auto& body = block->getRigidBody();

    EXPECT_NEAR(body.getPosition().x, 0.0, 0.001);

    body.setVelocity(cyclone::Vector3(2, 0, 0));

    EXPECT_NEAR(body.getVelocity().x, 2.0, 0.001);

    physicsWorld.Step(1.0);

    EXPECT_NEAR(body.getPosition().x, 2.0, 0.001);
}

TEST(PhysicsTest, DestroyEntityUnregistersPhysics)
{
    PhysicsWorld physicsWorld;
    SceneObjects sceneObjects(physicsWorld);

    auto id = sceneObjects.createEntity<PillarBlock>();
    ASSERT_TRUE(id.has_value());

    EXPECT_TRUE(sceneObjects.destroyEntity(*id));

    EXPECT_FALSE(physicsWorld.UnregisterObject(*id));
}