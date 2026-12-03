#ifndef ANGRY_BIRD_OBJECT_OBJECTPOOL_H
#define ANGRY_BIRD_OBJECT_OBJECTPOOL_H

#include <array>
#include <cstddef>
#include <optional>

#include "EntityId.h"
#include "ShotSettings.h"

template <typename T, std::size_t Capacity>
class ObjectPool
{
public:
    std::optional<EntityId> create()
    {
        for (std::size_t i = 0; i < Capacity; i++)
        {
            Slot& slot = m_slots[i];

            if (!slot.m_object.has_value())
            {
                slot.m_object.emplace();

                return EntityId{ i, slot.m_generation };
            }
        }

        return std::nullopt;
    }

    T* get(EntityId _id)
    {
        if (_id.m_index >= Capacity)
        {
            return nullptr;
        }

        Slot& slot = m_slots[_id.m_index];

        if (!slot.m_object.has_value())
        {
            return nullptr;
        }

        if (slot.m_generation != _id.m_generation)
        {
            return nullptr;
        }

        return &slot.m_object.value();
    }

    bool destroy(EntityId _id)
    {
        if (_id.m_index >= Capacity)
        {
            return false;
        }

        Slot& slot = m_slots[_id.m_index];

        if (!slot.m_object.has_value())
        {
            return false;
        }

        if (slot.m_generation != _id.m_generation)
        {
            return false;
        }

        slot.m_object.reset();
        slot.m_generation++;

        return true;
    }

    template <typename Function>
    void forEach(Function&& function)
    {
        for (Slot& slot : m_slots)
        {
            if (slot.m_object.has_value())
                function(slot.m_object.value());
        }
    }

    template <typename Function>
    void forEach(Function&& function) const
    {
        for (const Slot& slot : m_slots)
        {
            if (slot.m_object.has_value())
                function(slot.m_object.value());
        }
    }

    template <typename Function>
    void forEachWithId(Function&& function)
    {
        for (std::size_t i = 0; i < Capacity; i++)
        {
            Slot& slot = m_slots[i];

            if (slot.m_object.has_value())
            {
                EntityId id{ i, slot.m_generation };
                function(id, slot.m_object.value());
            }
        }
    }

    void clear()
    {
        for (Slot& slot : m_slots)
        {
            slot.m_object.reset();
            slot.m_generation++;
        }
    }

private:
    struct Slot
    {
        std::optional<T> m_object;
        EntityId::Generation m_generation = 1;
    };

    std::array<Slot, Capacity> m_slots{};
};

#endif