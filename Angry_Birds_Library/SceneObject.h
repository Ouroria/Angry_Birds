
#ifndef ANGRY_BIRD_SCENEOBJECTS_H
#define ANGRY_BIRD_SCENEOBJECTS_H

#include <concepts>
#include <optional>
#include <cstddef>
#include <algorithm>
#include <vector>
#include <iostream>

#include "ObjectPool.h"
#include "GameEntity.h"
#include "PhisicsWorld.h"

template <typename T>
concept GameEntityType = std::derived_from<T, GameEntity>;

class SceneObjects
{
public:
    explicit SceneObjects(PhysicsWorld& physicsWorld)
        : m_physicsWorld(physicsWorld)
    {
    }

    SceneObjects(const SceneObjects&) = delete;
    SceneObjects& operator=(const SceneObjects&) = delete;

    ~SceneObjects()
    {
        Clear();
    }

    template <GameEntityType T>
    std::optional<EntityId> createEntity()
    {
        T* entity = new T();

        auto id = m_entities.create();

        if (!id.has_value())
        {
            delete entity;
            return std::nullopt;
        }

        *m_entities.get(*id) = entity;

        if (!RegisterPhysics(*id, entity))
        {
            delete entity;
            *m_entities.get(*id) = nullptr;
            m_entities.destroy(*id);
            return std::nullopt;
        }

        return id;
    }

    void Draw()
    {
        m_entities.forEach(
            [](GameEntity*& entity)
            {
                if (entity != nullptr)
                    entity->Draw();
            }
        );
    }

    GameEntity* getEntity(EntityId id)
    {
        GameEntity** entity = m_entities.get(id);

        if (entity == nullptr)
            return nullptr;

        return *entity;
    }

    bool destroyEntity(EntityId id)
    {
        GameEntity** entity = m_entities.get(id);

        if (entity == nullptr)
            return false;

        m_physicsWorld.UnregisterObject(id);

        delete* entity;
        *entity = nullptr;

        return m_entities.destroy(id);
    }

    void update(cyclone::real dt)
    {
        m_entities.forEach(
            [dt](GameEntity*& entity)
            {
                if (entity != nullptr)
                    entity->Update(dt);
            }
        );

        RemoveEntitiesOnImpact();
        RemoveFallenEntities();
    }

    void draw() const
    {
        m_entities.forEach(
            [](GameEntity* const& entity)
            {
                if (entity != nullptr)
                    entity->Draw();
            }
        );
    }

    void Clear()
    {
        m_entities.forEachWithId(
            [this](EntityId id, GameEntity*& entity)
            {
                m_physicsWorld.UnregisterObject(id);

                delete entity;
                entity = nullptr;
            });

        m_entities.clear();
    }

    unsigned checkCollisions()
    {
        unsigned totalContacts = 0;

        m_entities.forEach([&](GameEntity*& entity)
            {
                if (entity != nullptr)
                    totalContacts += checkProjectileCollisions(entity);
            });

        return totalContacts;
    }

    void RemoveFallenEntities()
    {
        std::vector<EntityId> entitiesToDestroy;

        m_entities.forEachWithId(
            [&entitiesToDestroy](EntityId _id, GameEntity*& _entity)
            {
                if (_entity == nullptr || !_entity->IsProjectile())
                    return;

                const cyclone::Vector3& position =
                    _entity->getRigidBody().getPosition();

                if (position.y < 0.0f)
                    entitiesToDestroy.push_back(_id);
            });

        for (const EntityId& id : entitiesToDestroy)
            destroyEntity(id);
    }

    int getActiveProjectileCount() const
    {
        int count = 0;

        m_entities.forEach(
            [&count](GameEntity* const& entity)
            {
                if (entity != nullptr && entity->IsProjectile())
                    count++;
            });

        return count;
    }
    bool AreAllBlocksDestroyed() const
    {
        int blockCount = 0;

        m_entities.forEach(
            [&blockCount](GameEntity* const& entity)
            {
                if (entity != nullptr && entity->IsDestructible())
                    blockCount++;
            });

        return blockCount == 0;
    }

    bool IsScheduledForDestruction(
        const std::vector<EntityId>& entities,
        EntityId id) const
    {
        return std::find(
            entities.begin(),
            entities.end(),
            id) != entities.end();
    }

    void ScheduleDestruction(
        std::vector<EntityId>& entities,
        EntityId id)
    {
        if (!IsScheduledForDestruction(entities, id))
            entities.push_back(id);
    }

    bool HasProjectileHitBlock(
        GameEntity* projectile,
        GameEntity* block)
    {
        if (projectile == nullptr || block == nullptr)
            return false;

        auto* sphere = projectile->getCollisionSphere();
        auto* box = block->getCollisionBox();

        if (sphere == nullptr || box == nullptr)
            return false;

        if (sphere->body == nullptr || box->body == nullptr)
            return false;

        unsigned contacts = checkBoxCollision(block, sphere);

        if (contacts > 0)
        {
            const auto& p = sphere->body->getPosition();
            const auto& b = box->body->getPosition();
        }

        return contacts > 0;
    }

    bool IsValidProjectile(GameEntity* entity) const
    {
        return entity != nullptr &&
            entity->IsProjectile() &&
            entity->getCollisionSphere() != nullptr;
    }
    
    bool IsValidBlock(GameEntity* entity) const
    {
        return entity != nullptr &&
            entity->IsDestructible() &&
            entity->getCollisionBox() != nullptr;
    }

    void CheckProjectileAgainstBlocks(
        EntityId projectileId,
        GameEntity* projectile,
        std::vector<EntityId>& entitiesToDestroy)
    {
        if (!IsValidProjectile(projectile))
            return;

        m_entities.forEachWithId(
            [&](EntityId blockId, GameEntity*& block)
            {
                if (!IsValidBlock(block))
                    return;

                if (!HasProjectileHitBlock(projectile, block))
                    return;

                ScheduleDestruction(entitiesToDestroy, projectileId);
                ScheduleDestruction(entitiesToDestroy, blockId);
            });
    }

    void DestroyScheduledEntities(
        const std::vector<EntityId>& entities)
    {
        for (EntityId id : entities)
            destroyEntity(id);
    }

    void DetectImpactDestruction(
        std::vector<EntityId>& entitiesToDestroy)
    {
        m_entities.forEachWithId(
            [&](EntityId id, GameEntity*& entity)
            {
                CheckProjectileAgainstBlocks(
                    id, entity, entitiesToDestroy);
            });
    }

    void RemoveEntitiesOnImpact()
    {
        std::vector<EntityId> entitiesToDestroy;

        DetectImpactDestruction(entitiesToDestroy);
        DestroyScheduledEntities(entitiesToDestroy);
    }
private:
    static constexpr std::size_t m_capacity = 100;

    PhysicsWorld& m_physicsWorld;

    ObjectPool<GameEntity*, m_capacity> m_entities;

    unsigned checkProjectileCollisions(GameEntity* projectile)
    {
        unsigned totalContacts = 0;

        cyclone::CollisionSphere* sphere =
            projectile->getCollisionSphere();

        if (sphere == nullptr || sphere->body == nullptr)
            return 0;

        sphere->calculateInternals();

        m_entities.forEach([&](GameEntity*& object)
            {
                if (object != nullptr && object != projectile)
                    totalContacts += checkBoxCollision(object, sphere);
            });

        return totalContacts;
    }

    unsigned checkBoxCollision(
        GameEntity* object,
        cyclone::CollisionSphere* sphere)
    {
        cyclone::CollisionBox* box = object->getCollisionBox();

        if (box == nullptr || box->body == nullptr)
            return 0;

        box->calculateInternals();

        cyclone::Contact contacts[10];
        cyclone::CollisionData data{};

        data.contactArray = contacts;
        data.friction = 0.5f;
        data.restitution = 0.2f;
        data.tolerance = 0.1f;
        data.reset(10);

        return cyclone::CollisionDetector::boxAndSphere(
            *box, *sphere, &data);
    }

    bool RegisterPhysics(EntityId id, GameEntity* entity)
    {
        auto* sphere = entity->getCollisionSphere();

        if (sphere != nullptr)
            return m_physicsWorld.RegisterSphere(
                id, entity->getRigidBody(), *sphere
            );

        auto* box = entity->getCollisionBox();

        if (box != nullptr)
            return m_physicsWorld.RegisterBox(
                id, entity->getRigidBody(), *box
            );

        return true;
    }
};

#endif
