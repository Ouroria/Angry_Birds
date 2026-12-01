#ifndef ANGRY_BIRD_CUBEBLOCK_H
#define ANGRY_BIRD_CUBEBLOCK_H

#include "Block.h"

class CubeBlock : public Block
{
public:
    CubeBlock();
    ~CubeBlock() override;

    // Hérité via Block
    void Update(cyclone::real dt) override;
};

#endif