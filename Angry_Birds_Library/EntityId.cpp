#include "pch.h"
#include "EntityId.h"

bool EntityId::IsValid() const
{
    return m_index != InvalidIndex;
}

bool EntityId::operator==(const EntityId& _other) const
{
    return m_index == _other.m_index &&
        m_generation == _other.m_generation;
}

