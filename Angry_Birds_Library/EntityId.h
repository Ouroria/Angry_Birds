#ifndef ANGRY_BIRD_OBJECT_ENTITYID_H
#define ANGRY_BIRD_OBJECT_ENTITYID_H

#include <cstddef>
#include <cstdint>
#include <limits>

struct EntityId
{
    using Index = std::size_t;
    using Generation = std::uint64_t;

    static constexpr Index InvalidIndex =
        std::numeric_limits<Index>::max();

    Index m_index = InvalidIndex;
    Generation m_generation = 0;

    bool IsValid() const;

    bool operator==(const EntityId& _other) const;
};

#endif