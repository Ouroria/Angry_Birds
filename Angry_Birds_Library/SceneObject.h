#ifndef ANGRY_BIRD_SCENEOBJECTS_H
#define ANGRY_BIRD_SCENEOBJECTS_H

#include <memory>
#include <concepts>
#include <optional>
#include <type_traits>
#include <utility>
#include <cstddef>

#include "ObjectPool.h"
#include "GameEntity.h"

template <typename T>
concept GameEntityType =
    std::derived_from<T, GameEntity> &&
    !std::is_abstract_v<T> &&
    !std::same_as<T, GameEntity>;

class SceneObjects
{
public:
    template <typename T>
    std::optional<EntityId> createEntity()
    {
        std::unique_ptr<GameEntity> entity = std::make_unique<T>();

        auto id = m_entities.create();

        if (!id.has_value())
        {
            return std::nullopt;
        }

        *m_entities.get(*id) = std::move(entity);

        return id;
    }

    void Draw()
    {
        m_entities.forEach([](std::unique_ptr<GameEntity>& entity)
            {
                if (entity)
                {
                    entity->Draw();
                }
            });
    }

    GameEntity* getEntity(EntityId _id)
    {
        std::unique_ptr<GameEntity>* entity = m_entities.get(_id);

        if (entity == nullptr)
        {
            return nullptr;
        }

        return entity->get();
    }

    bool destroyEntity(EntityId _id)
    {
        return m_entities.destroy(_id);
    }

    void update(cyclone::real dt)
    {
        m_entities.forEach(
            [dt](std::unique_ptr<GameEntity>& entity)
            {
                if (entity)
                    entity->Update(dt);
            }
        );
    }

    void draw() const
    {
        m_entities.forEach(
            [](const std::unique_ptr<GameEntity>& entity)
            {
                if (entity)
                    entity->Draw();
            }
        );
    }

    void clear()
    {
        m_entities.clear();
        
    }

private:
    static constexpr std::size_t m_capacity = 100;

    ObjectPool<std::unique_ptr<GameEntity>, m_capacity> m_entities;
};

#endif