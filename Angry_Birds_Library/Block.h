#ifndef ANGRY_BIRD_BLOCK_H
#define ANGRY_BIRD_BLOCK_H

#include "GameEntity.h"

#include "../Cyclone_Library/include/body.h"
#include "../Cyclone_Library/include/collide_fine.h"

class Block : public GameEntity
{
protected:
    cyclone::CollisionBox m_collisionBox;

public:
    virtual ~Block() override;
    void Draw() override;
    cyclone::CollisionBox* getCollisionBox() override
    {
        return &m_collisionBox;
    }
};

#endif