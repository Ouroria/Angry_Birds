#ifndef ANGRY_BIRD_CUBEBLOCK_H
#define ANGRY_BIRD_CUBEBLOCK_H

#include "Block.h"

class CubeBlock : public Block
{
public:
    CubeBlock();
    ~CubeBlock() override;

    void Update(cyclone::real dt) override;

    bool IsDestructible() const override
    {
        return true;
    }
};

#endif